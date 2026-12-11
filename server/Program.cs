// Local level server for the GD decomp (not part of the decompilation).
// Speaks the request/response formats the 1.71-2.011 clients send and parse
// (see GameLevelManager.cpp, GJAccountManager.cpp, MusicDownloadManager.cpp). Run:  dotnet run --project server
// Data lives in server/data.json next to this file, account saves in server/saves/,
// custom songs in server/songs/<id>.mp3 (see getGJSongInfo).
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;

const string Secret = "Wmfd2893gb7";
const string DeleteSecret = "Wmfv2898gc9";
const string AdminSecret = "Wmfx2878gb9";
const string AccountSecret = "Wmfv3899gc9";
const string ModSecret = "Wmfp3879gc3";
const int PageSize = 10;

var dataPath = Path.Combine(AppContext.BaseDirectory, "..", "..", "..", "data.json");
var serverDir = Path.GetDirectoryName(Path.GetFullPath(dataPath))!;
var savesDir = Path.Combine(serverDir, "saves");
var songsDir = Path.Combine(serverDir, "songs");
var db = Db.Load(dataPath);
var gate = new object(); // ponytail: one global lock + full JSON rewrite per write; fine for a local server, move to SQLite if it ever gets real traffic
var gjpOk = new Dictionary<int, string>(); // last gjp that passed the (slow) password check, per account
// --dev (testing only): a TestBot account that accepts friend requests and answers messages, and a live view at /dev
var dev = args.Contains("--dev");
var botGreeted = new HashSet<int>(); // accounts the bot has sent its friend request and message to this run
if (dev) lock (gate) EnsureBot();

var builder = WebApplication.CreateBuilder(args);
builder.Logging.SetMinimumLevel(LogLevel.Warning);
var app = builder.Build();
app.Urls.Add("http://127.0.0.1:7171");

app.MapGet("/songs/{id:int}.mp3", (int id) =>
{
    var file = Path.Combine(songsDir, $"{id}.mp3");
    return File.Exists(file) ? Results.File(file, "audio/mpeg") : Results.NotFound();
});

// 2.0 opens this in the browser from the account pages
app.MapGet("/database/accounts/accountManagement.php", () =>
    Results.Content("<html><body><p>This is the local OpenDash server. Accounts are managed in server/data.json.</p></body></html>", "text/html"));

// 1.9 adds the 19 suffix to most names and moves accounts under /accounts; 2.0 uses 20 and 21
app.MapPost("/database/{name}.php", (string name, HttpRequest req) => Serve(name, req));
app.MapPost("/database/accounts/{name}.php", (string name, HttpRequest req) => Serve(name, req));

app.MapGet("/dev", () =>
{
    if (!dev) return Results.NotFound();
    lock (gate) return Results.Content(DevPage(), "text/html");
});

app.Run();

async Task<IResult> Serve(string name, HttpRequest req)
{
    var ver = 0;
    if (name.EndsWith("19") || name.EndsWith("20") || name.EndsWith("21"))
    {
        ver = int.Parse(name[^2..]);
        name = name[..^2];
    }
    // the client never URL-encodes, so the body is split by hand and values are kept byte-for-byte
    using var reader = new StreamReader(req.Body, Encoding.Latin1);
    var body = await reader.ReadToEndAsync();
    var p = new Dictionary<string, string>();
    foreach (var pair in body.Split('&'))
    {
        var eq = pair.IndexOf('=');
        if (eq > 0) p[pair[..eq]] = pair[(eq + 1)..];
    }

    string result;
    lock (gate)
    {
        try { result = Handle(name, p, ver); if (dev) RunBot(); }
        catch (Exception e) { Console.WriteLine($"{name}: {e.Message}"); result = "-1"; }
    }
    Console.WriteLine($"{name}{(ver > 0 ? ver : "")} -> {(result.Length > 80 ? result[..80] + "..." : result)}");
    return Results.Bytes(Encoding.Latin1.GetBytes(result), "text/html");
}

Account Bot() => db.Accounts.First(a => a.Name == "TestBot");

void EnsureBot()
{
    if (db.Accounts.Any(a => a.Name == "TestBot")) return;
    // nobody logs in as the bot, so its password is random and never shown
    var bot = Account.Create(db.Accounts.Count + 1, "TestBot", "", Convert.ToHexString(RandomNumberGenerator.GetBytes(12)));
    db.Accounts.Add(bot);
    db.Users.Add(new User { Id = db.Users.Count + 1, AccountId = bot.Id, Name = "TestBot", Icon = 1, Color2 = 3 });
    db.Save();
}

void BotSend(Account bot, int to, string subject, string body) =>
    db.Messages.Add(new Message { Id = ++db.LastMessageId, From = bot.Id, To = to, Sent = DateTime.Now,
        Subject = Db.B64(subject), Body = Db.B64(Db.Xor(body, "14251")) });

// after every request: accept requests sent to the bot, answer its unread messages, greet accounts once per run
void RunBot()
{
    var bot = Bot();
    var changed = false;
    foreach (var r in db.FriendRequests.Where(r => r.To == bot.Id).ToList())
    {
        db.FriendRequests.Remove(r);
        changed = true;
        if (db.Accounts.FirstOrDefault(a => a.Id == r.From) is not { } other) continue;
        foreach (var (a, b) in new[] { (bot, other), (other, bot) })
        {
            if (!a.Friends.Contains(b.Id)) a.Friends.Add(b.Id);
            if (!a.NewFriends.Contains(b.Id)) a.NewFriends.Add(b.Id);
        }
    }
    foreach (var m in db.Messages.Where(m => m.To == bot.Id && !m.Read).ToList())
    {
        m.Read = true;
        BotSend(bot, m.From, "Re: " + Db.UnB64(m.Subject), "TestBot got your message: " + Db.Xor(Db.UnB64(m.Body), "14251"));
        changed = true;
    }
    foreach (var a in db.Accounts.Where(a => a != bot && botGreeted.Add(a.Id)).ToList())
    {
        if (!a.Friends.Contains(bot.Id) && !db.FriendRequests.Any(r => (r.From == bot.Id && r.To == a.Id) || (r.From == a.Id && r.To == bot.Id)))
            db.FriendRequests.Add(new FriendRequest { Id = ++db.LastRequestId, From = bot.Id, To = a.Id, Comment = Db.B64("hi from TestBot"), Sent = DateTime.Now });
        BotSend(bot, a.Id, "Hello", "This is TestBot. Send me a message and I'll answer.");
        changed = true;
    }
    if (changed) db.Save();
}

string DevPage()
{
    string H(object o) => System.Net.WebUtility.HtmlEncode(o?.ToString() ?? "");
    string N(int accountId) => db.Accounts.FirstOrDefault(a => a.Id == accountId)?.Name ?? (accountId == 0 ? "" : $"#{accountId}");
    string Ns(IEnumerable<int> ids) => string.Join(", ", ids.Select(N));
    var sb = new StringBuilder("<html><head><meta charset='utf-8'><meta http-equiv='refresh' content='2'><title>OpenDash dev</title><style>"
        + "body{font:13px system-ui;margin:16px;background:#1b1b1f;color:#ddd}h2{margin:18px 0 6px;font-size:15px}"
        + "table{border-collapse:collapse}td,th{border:1px solid #444;padding:3px 8px;text-align:left;vertical-align:top}th{background:#2a2a30}"
        + "</style></head><body><b>OpenDash local server</b> &middot; refreshes every 2 s");
    void Table(string title, string[] cols, IEnumerable<object[]> rows)
    {
        var list = rows.ToList();
        sb.Append($"<h2>{H(title)} ({list.Count})</h2><table><tr>{string.Concat(cols.Select(c => $"<th>{H(c)}</th>"))}</tr>");
        foreach (var r in list) sb.Append($"<tr>{string.Concat(r.Select(c => $"<td>{H(c)}</td>"))}</tr>");
        sb.Append("</table>");
    }
    Table("Accounts", new[] { "id", "name", "mod", "messages", "friend req.", "friends", "unseen friends", "blocked" },
        db.Accounts.Select(a => new object[] { a.Id, a.Name, a.Mod, a.MessageSetting, a.FriendSetting, Ns(a.Friends), Ns(a.NewFriends), Ns(a.Blocked) }));
    Table("Friend requests", new[] { "id", "from", "to", "comment", "sent", "read" },
        db.FriendRequests.OrderByDescending(r => r.Id).Select(r => new object[] { r.Id, N(r.From), N(r.To), Db.UnB64(r.Comment), Db.Ago(r.Sent) + " ago", r.Read }));
    Table("Messages", new[] { "id", "from", "to", "subject", "body", "sent", "read", "deleted (sender/recipient)" },
        db.Messages.OrderByDescending(m => m.Id).Select(m => new object[] { m.Id, N(m.From), N(m.To), Db.UnB64(m.Subject),
            Db.Xor(Db.UnB64(m.Body), "14251"), Db.Ago(m.Sent) + " ago", m.Read, $"{m.FromDeleted}/{m.ToDeleted}" }));
    Table("Comments", new[] { "id", "on", "by user", "text", "likes", "posted" },
        db.Comments.OrderByDescending(c => c.Id).Select(c => new object[] { c.Id, c.LevelId != 0 ? $"level {c.LevelId}" : $"profile of {N(c.AccountId)}",
            db.Users.FirstOrDefault(u => u.Id == c.UserId)?.Name ?? $"#{c.UserId}", Db.UnB64(c.Text), c.Likes - c.Dislikes, Db.Ago(c.Posted) + " ago" }));
    Table("Users (scores)", new[] { "id", "name", "account", "stars", "demons", "coins", "user coins" },
        db.Users.Select(u => new object[] { u.Id, u.Name, N(u.AccountId), u.Stars, u.Demons, u.Coins, u.UserCoins }));
    Table("Levels", new[] { "id", "name", "by user", "version", "stars", "featured", "coins", "coins verified", "downloads", "likes" },
        db.Levels.OrderByDescending(l => l.Id).Select(l => new object[] { l.Id, l.Name, db.Users.FirstOrDefault(u => u.Id == l.UserId)?.Name ?? $"#{l.UserId}",
            l.Version, l.Stars, l.Featured, l.Coins, l.CoinsVerified, l.Downloads, l.Likes - l.Dislikes }));
    return sb.Append("</body></html>").ToString();
}

string Handle(string name, Dictionary<string, string> p, int ver)
{
    string S(string k) => p.TryGetValue(k, out var v) ? v : "";
    int I(string k) => int.TryParse(S(k), out var v) ? v : 0;
    bool Ok(string secret) => S("secret") == secret;
    var v19 = ver >= 19;
    var v20 = ver >= 20;

    // 2.0 sends accountID + gjp (the password, XOR "37526" + base64) on account-bound requests; a bad gjp fails the request.
    // 1.9 sends no gjp: there the account is identified by accountID / udid without a password, as before.
    Account me = null;
    if (p.ContainsKey("gjp"))
    {
        me = db.Accounts.FirstOrDefault(a => a.Id == I("accountID"));
        if (me == null) return "-1";
        if (!(gjpOk.TryGetValue(me.Id, out var good) && good == S("gjp")))
        {
            if (!me.Check(Db.Xor(Db.UnB64(S("gjp")), "37526"))) return "-1";
            gjpOk[me.Id] = S("gjp");
        }
    }

    bool Owns(int userId) => db.Users.FirstOrDefault(u => u.Id == userId) is { } u
        && ((S("udid") != "" && u.Udid == S("udid")) || (I("accountID") > 0 && u.AccountId == I("accountID")));
    string UserList(IEnumerable<int> ids) => string.Join("|", ids.Distinct().Select(id => db.Users.FirstOrDefault(x => x.Id == id))
        .Where(u => u != null).Select(u => $"{u!.Id}:{u.Name}:{u.AccountId}"));
    Account Login() => db.Accounts.FirstOrDefault(a => a.Name.Equals(S("userName"), StringComparison.OrdinalIgnoreCase) && a.Check(S("password")));
    string SavePath(Account a) => Path.Combine(savesDir, $"{a.Id}.txt");
    Account Acc(int id) => db.Accounts.FirstOrDefault(a => a.Id == id);
    // an account that never logged in from the game has no user row yet; it shows with user ID 0
    User UserOf(int accountId) => db.Users.FirstOrDefault(u => u.AccountId == accountId) ?? new User { AccountId = accountId, Name = Acc(accountId)?.Name ?? "" };
    int Points(User u) => db.Levels.Count(l => l.UserId == u.Id && l.Stars > 0) + db.Levels.Count(l => l.UserId == u.Id && l.Featured > 0);
    // keys read by GJUserScore::create
    string Score(User u) => $"1:{u.Name}:2:{u.Id}:3:{u.Stars}:4:{u.Demons}:8:{Points(u)}:9:{u.Icon}:10:{u.Color1}:11:{u.Color2}:13:{u.Coins}:14:{u.IconType}:15:{u.Special}:16:{u.AccountId}:17:{u.UserCoins}";
    string PageInfo(int total, int offset) => $"{total}:{offset}:{PageSize}";
    List<int> Ids(string list) => list.Split(',', StringSplitOptions.RemoveEmptyEntries).Select(int.Parse).ToList();

    switch (name)
    {
        case "uploadGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var user = db.UserFor(S("udid"), S("userName"), I("accountID"));
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID") && Owns(l.UserId));
            if (level == null)
            {
                level = new Level { Id = ++db.LastLevelId, Udid = S("udid"), UserId = user.Id, Uploaded = DateTime.Now };
                db.Levels.Add(level);
            }
            level.Name = Db.Clean(S("levelName"));
            // 2.0 sends the description base64'd; it is stored plain so 1.9 and 2.0 read the same text
            level.Desc = Db.Clean(v20 ? Db.UnB64(S("levelDesc")) : S("levelDesc"));
            level.Version = I("levelVersion");
            level.Length = I("levelLength");
            level.AudioTrack = I("audioTrack");
            level.GameVersion = I("gameVersion");
            level.Auto = I("auto") != 0;
            level.Password = I("password");
            level.LevelString = S("levelString");
            level.Replay = S(v20 ? "levelInfo" : "levelReplay");
            level.Original = I("original");
            level.TwoPlayer = I("twoPlayer") != 0;
            level.SongId = I("songID");
            level.Objects = I("objects");
            level.Coins = I("coins");
            level.RequestedStars = I("requestedStars");
            level.ExtraString = S("extraString");
            level.Updated = DateTime.Now;
            db.Save();
            return level.Id.ToString();
        }
        case "getGJLevels":
        {
            if (!Ok(Secret)) return "-1";
            var q = db.Levels.AsEnumerable();
            var str = S("str");
            switch (I("type"))
            {
                case 0:
                    q = int.TryParse(str, out var id) ? q.Where(l => l.Id == id)
                        : q.Where(l => l.Name.Contains(str, StringComparison.OrdinalIgnoreCase)).OrderByDescending(l => l.Likes);
                    break;
                case 1: q = q.OrderByDescending(l => l.Downloads); break;
                case 2: q = q.OrderByDescending(l => l.Likes); break;
                case 3: q = q.Where(l => l.Uploaded > DateTime.Now.AddDays(-7)).OrderByDescending(l => l.Likes); break;
                case 5: q = q.Where(l => l.UserId.ToString() == str).OrderByDescending(l => l.Id); break;
                case 6: q = q.Where(l => l.Featured > 0).OrderByDescending(l => l.Featured).ThenByDescending(l => l.Id); break;
                case 7: q = q.Where(l => l.Stars == 0 && l.Length >= 1).OrderByDescending(l => l.Id); break;
                case 8:
                case 11: q = q.Where(l => l.Stars > 0).OrderByDescending(l => l.Id); break;
                case 10: // map pack: the pack's level IDs
                {
                    var ids = Ids(str);
                    q = q.Where(l => ids.Contains(l.Id)).OrderBy(l => ids.IndexOf(l.Id));
                    break;
                }
                case 12: // followed accounts
                case 13: // friends
                {
                    if (I("type") == 13 && me == null) return "-1";
                    var accounts = I("type") == 12 ? Ids(S("followed")) : me!.Friends;
                    var users = db.Users.Where(u => u.AccountId > 0 && accounts.Contains(u.AccountId)).Select(u => u.Id).ToHashSet();
                    q = q.Where(l => users.Contains(l.UserId)).OrderByDescending(l => l.Id);
                    break;
                }
                default: q = q.OrderByDescending(l => l.Id); break;
            }

            var diff = S("diff");
            if (diff == "-1") q = q.Where(l => l.AvgDifficulty == 0 && !l.Demon && !l.Auto);
            else if (diff == "-2") q = q.Where(l => l.Demon);
            else if (diff == "-3") q = q.Where(l => l.Auto);
            else if (diff != "-" && diff != "")
            {
                var set = diff.Split(',').Select(int.Parse).ToHashSet();
                q = q.Where(l => set.Contains(l.AvgDifficulty) && !l.Demon && !l.Auto);
            }
            var len = S("len");
            if (len != "-" && len != "")
            {
                var set = len.Split(',').Select(int.Parse).ToHashSet();
                q = q.Where(l => set.Contains(l.Length));
            }
            if (I("star") != 0) q = q.Where(l => l.Stars > 0);
            if (I("noStar") != 0) q = q.Where(l => l.Stars == 0);
            if (I("original") != 0) q = q.Where(l => l.Original == 0);
            if (I("twoPlayer") != 0) q = q.Where(l => l.TwoPlayer);
            if (I("coins") != 0) q = q.Where(l => l.Coins > 0 && l.CoinsVerified);
            if (v19 && p.ContainsKey("song"))
                q = I("customSong") != 0 ? q.Where(l => l.SongId == I("song")) : q.Where(l => l.SongId == 0 && l.AudioTrack == I("song") - 1);
            if (I("featured") != 0) q = q.Where(l => l.Featured > 0);
            if (I("uncompleted") != 0)
            {
                var done = S("completedLevels").Trim('(', ')').Split(',', StringSplitOptions.RemoveEmptyEntries).Select(int.Parse).ToHashSet();
                q = q.Where(l => !done.Contains(l.Id));
            }

            var all = q.ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-1";
            var songs = v19 ? "#" + string.Join("~:~", page.Select(l => l.SongId).Where(id => id > 0).Distinct().Select(SongInfo).Where(x => x != null)) : "";
            var response = string.Join("|", page.Select(l => l.Info(false, v20))) + "#" + UserList(page.Select(l => l.UserId)) + songs + "#" + PageInfo(all.Count, offset);
            // 2.011 (onGetOnlineLevelsCompleted): first and last digit of each level ID, its stars and coinsVerified
            return ver >= 21 ? response + "#" + Db.ListHash(page.Select(l => (l.Id, l.Stars, l.CoinsVerified ? 1 : 0))) : response;
        }
        case "downloadGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (level == null) return "-1";
            if (I("inc") != 0) { level.Downloads++; db.Save(); }
            // 21 is the download (2.011 onDownloadLevelCompleted checks "<level>#<hash>"); 20 is the update check, parsed whole
            return ver >= 21 ? level.Info(true, true) + "#" + Db.LevelHash(level.LevelString) : level.Info(true, v20);
        }
        case "updateGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (level == null) return "-1";
            // the client treats a reply without key 4 as "info only"
            return level.Info(level.Version > I("levelVersion"));
        }
        case "deleteGJLevelUser":
        {
            if (!Ok(DeleteSecret)) return "-1";
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID") && Owns(l.UserId));
            if (level == null) return "-1";
            db.Levels.Remove(level);
            db.Comments.RemoveAll(c => c.LevelId == level.Id);
            db.Save();
            return "1";
        }
        case "updateGJDesc":
        {
            if (!Ok(Secret)) return "-1";
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID") && Owns(l.UserId));
            if (level == null) return "-1";
            level.Desc = Db.Clean(Db.UnB64(S("levelDesc")));
            db.Save();
            return "1";
        }
        case "likeGJLevel":
        case "likeGJItem":
        {
            if (!Ok(Secret)) return "-1";
            var like = name == "likeGJLevel" || I("like") != 0;
            var id = name == "likeGJLevel" ? I("levelID") : I("itemID");
            if (name == "likeGJLevel" || I("type") == 1)
            {
                var l = db.Levels.FirstOrDefault(x => x.Id == id);
                if (l == null) return "-1";
                if (like) l.Likes++; else l.Dislikes++;
            }
            else // 2 level comment, 3 account comment
            {
                var c = db.Comments.FirstOrDefault(x => x.Id == id);
                if (c == null) return "-1";
                if (like) c.Likes++; else c.Dislikes++;
            }
            db.Save();
            return "1";
        }
        case "rateGJLevel":
        case "rateGJStars":
        {
            if (!Ok(Secret)) return "-1";
            var l = db.Levels.FirstOrDefault(x => x.Id == I("levelID"));
            if (l == null) return "-1";
            var rating = I(p.ContainsKey("stars") ? "stars" : "rating");
            if (name == "rateGJLevel") { l.Ratings++; l.RatingsSum += Math.Clamp(rating, 1, 5); }
            else { l.StarRatings++; l.StarRatingsSum += Math.Clamp(rating, 1, 10); }
            db.Save();
            return "1";
        }
        case "reportGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var l = db.Levels.FirstOrDefault(x => x.Id == I("levelID"));
            if (l == null) return "-1";
            l.Reports++;
            db.Save();
            return "1";
        }
        case "setGJFeaturedAdmin":
        case "setGJStarsAdmin":
        {
            if (!Ok(AdminSecret)) return "-1";
            var l = db.Levels.FirstOrDefault(x => x.Id == I("levelID"));
            if (l == null) return "-1";
            if (name == "setGJFeaturedAdmin") l.Featured = I("featured");
            else { l.Stars = I("stars"); l.Demon = l.Stars >= 10; }
            db.Save();
            return "1";
        }
        // 2.0 moderators: set "Mod": true on an account in data.json by hand.
        // A mod's suggestion is applied directly; -2 tells the client it has no rating power.
        case "requestUserAccess":
            if (!Ok(Secret)) return "-1";
            return me?.Mod == true ? "1" : "-1";
        case "suggestGJStars":
        {
            if (!Ok(ModSecret)) return "-1";
            if (me?.Mod != true) return "-2";
            var l = db.Levels.FirstOrDefault(x => x.Id == I("levelID"));
            if (l == null) return "-1";
            l.Stars = Math.Clamp(I("stars"), 1, 10);
            l.Demon = l.Stars == 10;
            l.Auto = l.Stars == 1;
            // difficulty face (GJGameLevel::getAverageDifficulty): 2 easy, 3 normal, 4-5 hard, 6-7 harder, 8-9 insane
            l.Ratings = 10;
            l.RatingsSum = (l.Stars switch { <= 2 => 1, 3 => 2, <= 5 => 3, <= 7 => 4, _ => 5 }) * 10;
            l.Featured = I("feature") != 0 ? Math.Max(l.Featured, 1) : 0;
            db.Save();
            return "1";
        }
        case "uploadGJComment":
        {
            if (!Ok(Secret)) return "-1";
            if (db.Levels.All(l => l.Id != I("levelID"))) return "-1";
            var user = db.UserFor(S("udid"), S("userName"), I("accountID"));
            // 2.0 sends the text base64'd; stored plain so 1.9 and 2.0 read the same text
            db.Comments.Add(new Comment { Id = ++db.LastCommentId, LevelId = I("levelID"), UserId = user.Id, Udid = S("udid"),
                Text = Db.Clean(v20 ? Db.UnB64(S("comment")) : S("comment")), Posted = DateTime.Now });
            db.Save();
            return "1";
        }
        case "getGJComments":
        {
            if (!Ok(Secret)) return "-1";
            var all = db.Comments.Where(c => c.LevelId == I("levelID")).OrderByDescending(c => c.Id).ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-1";
            int AccOf(int userId) => db.Users.FirstOrDefault(x => x.Id == userId)?.AccountId ?? 0;
            // keys read by GJComment::create; 2.0 adds 9 (date, shown as "<date> ago") and expects the text base64'd
            return string.Join("|", page.Select(c => $"2~{(v20 ? Db.B64(c.Text) : c.Text)}~3~{c.UserId}~4~{c.Likes}~5~{c.Dislikes}~6~{c.Id}~7~0~8~{AccOf(c.UserId)}"
                    + (v20 ? $"~9~{Db.Ago(c.Posted)}" : "")))
                + "#" + UserList(page.Select(c => c.UserId)) + "#" + PageInfo(all.Count, offset);
        }
        case "deleteGJComment":
        {
            if (!Ok(Secret)) return "-1";
            var c = db.Comments.FirstOrDefault(x => x.Id == I("commentID") && x.LevelId > 0);
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (c == null || !(Owns(c.UserId) || (level != null && Owns(level.UserId)))) return "-1";
            db.Comments.Remove(c);
            db.Save();
            return "1";
        }
        // account comments are comments with LevelId 0 and the owner's AccountId
        case "uploadGJAccComment":
        {
            if (!Ok(Secret) || me == null) return "-1";
            db.Comments.Add(new Comment { Id = ++db.LastCommentId, AccountId = me.Id, UserId = UserOf(me.Id).Id,
                Text = Db.Clean(Db.UnB64(S("comment"))), Posted = DateTime.Now });
            db.Save();
            return "1";
        }
        case "getGJAccountComments":
        {
            if (!Ok(Secret)) return "-1";
            var all = db.Comments.Where(c => c.LevelId == 0 && c.AccountId == I("accountID")).OrderByDescending(c => c.Id).ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize);
            // "<comments>#<page info>"; an empty list is still a valid reply
            return string.Join("|", page.Select(c => $"2~{Db.B64(c.Text)}~4~{c.Likes}~5~{c.Dislikes}~6~{c.Id}~7~0~9~{Db.Ago(c.Posted)}"))
                + "#" + PageInfo(all.Count, offset);
        }
        case "deleteGJAccComment":
        {
            if (!Ok(Secret) || me == null) return "-1";
            if (db.Comments.RemoveAll(c => c.Id == I("commentID") && c.LevelId == 0 && c.AccountId == me.Id) == 0) return "-1";
            db.Save();
            return "1";
        }
        case "updateGJUserScore":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.UserFor(S("udid"), S("userName"), I("accountID"));
            u.Stars = I("stars"); u.Demons = I("demons"); u.Coins = I("coins"); u.UserCoins = I("userCoins");
            u.Icon = I("icon"); u.Color1 = I("color1"); u.Color2 = I("color2");
            u.IconType = I("iconType"); u.Special = I("special");
            if (p.ContainsKey("accIcon"))
            {
                u.AccIcon = I("accIcon"); u.AccShip = I("accShip"); u.AccBall = I("accBall"); u.AccBird = I("accBird");
                u.AccDart = I("accDart"); u.AccRobot = I("accRobot"); u.AccGlow = I("accGlow");
            }
            db.Save();
            return u.Id.ToString();
        }
        case "submitGJUserInfo":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.Users.FirstOrDefault(x => x.Udid == S("udid") || (I("accountID") > 0 && x.AccountId == I("accountID")));
            if (u == null) return "-1";
            // "1,<id>,2,<attempts>,3,<jumps>,4,<length>" per level, ';'-separated
            u.CompletedLevels = S("levelsInfo").Split(';', StringSplitOptions.RemoveEmptyEntries)
                .Select(e => e.Split(',')).Where(f => f.Length > 1).Select(f => int.Parse(f[1])).ToList();
            db.Save();
            return "1";
        }
        case "getGJScores":
        case "getGJCreators":
        {
            if (!Ok(Secret)) return "-1";
            var creators = name == "getGJCreators" || S("type") == "creators";
            IEnumerable<User> users = db.Users;
            if (S("type") == "friends")
            {
                if (me == null) return "-1";
                users = users.Where(u => u.AccountId == me.Id || (u.AccountId > 0 && me.Friends.Contains(u.AccountId)));
            }
            var ranked = (creators ? users.Where(u => Points(u) > 0).OrderByDescending(Points)
                                   : users.Where(u => u.Stars > 0 || S("type") == "friends").OrderByDescending(u => u.Stars))
                .Select((u, i) => (u, rank: i + 1)).ToList();
            var shown = ranked.Take(100);
            if (!creators && S("type") == "relative")
            {
                var accountId = me?.Id ?? I("accountID");
                var mine = ranked.FindIndex(r => (S("udid") != "" && r.u.Udid == S("udid")) || (accountId > 0 && r.u.AccountId == accountId));
                if (mine >= 0) shown = ranked.Skip(Math.Max(0, mine - 12)).Take(25);
            }
            var list = shown.Select(r => Score(r.u) + $":6:{r.rank}:7:{r.u.Udid}").ToList();
            return list.Count == 0 ? "-1" : string.Join("|", list);
        }
        case "getGJUsers":
        {
            if (!Ok(Secret)) return "-1";
            var str = S("str");
            var all = (int.TryParse(str, out var id) ? db.Users.Where(u => u.Id == id)
                : db.Users.Where(u => str != "" && u.Name.Contains(str, StringComparison.OrdinalIgnoreCase)).OrderByDescending(u => u.Stars)).ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-1";
            // the client parses the whole reply as scores, so the page info lands on the last entry's last value (17, user coins)
            return string.Join("|", page.Select(Score)) + "#" + PageInfo(all.Count, offset);
        }
        case "getGJUserInfo":
        {
            if (!Ok(Secret)) return "-1";
            var target = Acc(I("targetAccountID"));
            if (target == null || (me != null && target.Blocked.Contains(me.Id))) return "-1";
            var u = UserOf(target.Id);
            var incoming = me == null ? null : db.FriendRequests.FirstOrDefault(r => r.From == target.Id && r.To == me.Id);
            // GJFriendStatus: 0 none, 1 friend, 2 blocked, 3 incoming request, 4 outgoing request
            var status = me == null || me == target ? 0
                : me.Blocked.Contains(target.Id) ? 2
                : me.Friends.Contains(target.Id) ? 1
                : incoming != null ? 3
                : db.FriendRequests.Any(r => r.From == me.Id && r.To == target.Id) ? 4 : 0;
            var rank = u.Stars > 0 ? db.Users.Count(x => x.Stars > u.Stars) + 1 : 0;
            // 29 marks a full user info reply (GJUserScore::create)
            var info = Score(u) + $":18:{target.MessageSetting}:19:{target.FriendSetting}:20:{target.YouTube}:21:{u.AccIcon}:22:{u.AccShip}"
                + $":23:{u.AccBall}:24:{u.AccBird}:25:{u.AccDart}:26:{u.AccRobot}:28:{u.AccGlow}:29:1:30:{rank}:31:{status}";
            if (incoming != null) info += $":32:{incoming.Id}:35:{incoming.Comment}:37:{Db.Ago(incoming.Sent)}";
            if (me == target)
                info += $":38:{db.Messages.Count(m => m.To == me.Id && !m.Read && !m.ToDeleted)}"
                    + $":39:{db.FriendRequests.Count(r => r.To == me.Id && !r.Read)}:40:{me.NewFriends.Count}";
            return info;
        }
        case "updateGJAccSettings":
        {
            if (!Ok(AccountSecret) || me == null) return "-1";
            me.MessageSetting = Math.Clamp(I("mS"), 0, 2);
            me.FriendSetting = Math.Clamp(I("frS"), 0, 1);
            me.YouTube = Db.Clean(S("yt"));
            db.Save();
            return "1";
        }
        // ---- friends, blocks, messages (2.0); all need a logged-in account ----
        case "uploadFriendRequest":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var target = Acc(I("toAccountID"));
            if (target == null || target == me || target.FriendSetting == 1 || target.Blocked.Contains(me.Id) || me.Blocked.Contains(target.Id)
                || me.Friends.Contains(target.Id) || db.FriendRequests.Any(r => (r.From == me.Id && r.To == target.Id) || (r.From == target.Id && r.To == me.Id)))
                return "-1";
            db.FriendRequests.Add(new FriendRequest { Id = ++db.LastRequestId, From = me.Id, To = target.Id, Comment = Db.Clean(S("comment")), Sent = DateTime.Now });
            db.Save();
            return "1";
        }
        case "getGJFriendRequests":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var sent = I("getSent") != 0;
            var all = db.FriendRequests.Where(r => sent ? r.From == me.Id : r.To == me.Id).OrderByDescending(r => r.Id).ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-2";
            // each entry is read as both a GJUserScore (the other account) and a GJFriendRequest; 41 marks it unread
            return string.Join("|", page.Select(r => Score(UserOf(sent ? r.To : r.From))
                    + $":32:{r.Id}:35:{r.Comment}:37:{Db.Ago(r.Sent)}:41:{(!sent && !r.Read ? 1 : 0)}"))
                + "#" + PageInfo(all.Count, offset);
        }
        case "readGJFriendRequest":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var r = db.FriendRequests.FirstOrDefault(x => x.Id == I("requestID") && x.To == me.Id);
            if (r == null) return "-1";
            r.Read = true;
            db.Save();
            return "1";
        }
        case "deleteGJFriendRequests":
        {
            if (!Ok(Secret) || me == null) return "-1";
            // isSender: requests I sent to them, else requests they sent to me
            var sender = I("isSender") != 0;
            var others = p.ContainsKey("accounts") ? Ids(S("accounts")) : new List<int> { I("targetAccountID") };
            db.FriendRequests.RemoveAll(r => sender ? r.From == me.Id && others.Contains(r.To) : r.To == me.Id && others.Contains(r.From));
            db.Save();
            return "1";
        }
        case "acceptGJFriendRequest":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var r = db.FriendRequests.FirstOrDefault(x => x.Id == I("requestID") && x.To == me.Id && x.From == I("targetAccountID"));
            var other = r == null ? null : Acc(r.From);
            if (other == null) return "-1";
            db.FriendRequests.RemoveAll(x => (x.From == other.Id && x.To == me.Id) || (x.From == me.Id && x.To == other.Id));
            foreach (var (a, b) in new[] { (me, other), (other, me) })
            {
                if (!a.Friends.Contains(b.Id)) a.Friends.Add(b.Id);
                if (!a.NewFriends.Contains(b.Id)) a.NewFriends.Add(b.Id);
            }
            db.Save();
            return "1";
        }
        case "removeGJFriend":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var other = Acc(I("targetAccountID"));
            if (other == null) return "-1";
            me.Unfriend(other);
            db.Save();
            return "1";
        }
        case "blockGJUser":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var other = Acc(I("targetAccountID"));
            if (other == null || other == me) return "-1";
            if (!me.Blocked.Contains(other.Id)) me.Blocked.Add(other.Id);
            me.Unfriend(other);
            db.FriendRequests.RemoveAll(x => (x.From == other.Id && x.To == me.Id) || (x.From == me.Id && x.To == other.Id));
            db.Save();
            return "1";
        }
        case "unblockGJUser":
        {
            if (!Ok(Secret) || me == null) return "-1";
            me.Blocked.Remove(I("targetAccountID"));
            db.Save();
            return "1";
        }
        case "getGJUserList":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var friends = I("type") == 0;
            // the client drops entries without a user or account ID; 41 marks a new friend
            var list = (friends ? me.Friends : me.Blocked).Select(UserOf).Where(u => u.Id > 0)
                .Select(u => Score(u) + $":41:{(friends && me.NewFriends.Contains(u.AccountId) ? 1 : 0)}").ToList();
            if (friends && me.NewFriends.Count > 0) { me.NewFriends.Clear(); db.Save(); }
            return list.Count == 0 ? "-2" : string.Join("|", list);
        }
        case "uploadGJMessage":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var target = Acc(I("toAccountID"));
            // message setting: 0 all, 1 friends only, 2 none
            if (target == null || target == me || target.Blocked.Contains(me.Id) || me.Blocked.Contains(target.Id)
                || target.MessageSetting == 2 || (target.MessageSetting == 1 && !target.Friends.Contains(me.Id)))
                return "-1";
            // subject is base64, body XOR "14251" + base64: both kept as sent and decoded by the client
            db.Messages.Add(new Message { Id = ++db.LastMessageId, From = me.Id, To = target.Id,
                Subject = Db.Clean(S("subject")), Body = Db.Clean(S("body")), Sent = DateTime.Now });
            db.Save();
            return "1";
        }
        case "getGJMessages":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var sent = I("getSent") != 0;
            var all = db.Messages.Where(m => sent ? m.From == me.Id && !m.FromDeleted : m.To == me.Id && !m.ToDeleted).OrderByDescending(m => m.Id).ToList();
            var offset = I("page") * PageSize;
            var page = all.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-2";
            return string.Join("|", page.Select(m => MessageInfo(m, sent, false))) + "#" + PageInfo(all.Count, offset);
        }
        case "downloadGJMessage":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var m = db.Messages.FirstOrDefault(x => x.Id == I("messageID") && (x.From == me.Id || x.To == me.Id));
            if (m == null) return "-1";
            var sender = m.To != me.Id || (I("isSender") != 0 && m.From == me.Id);
            if (!sender && !m.Read) { m.Read = true; db.Save(); }
            return MessageInfo(m, sender, true);
        }
        case "deleteGJMessages":
        {
            if (!Ok(Secret) || me == null) return "-1";
            var sender = I("isSender") != 0;
            var ids = p.ContainsKey("messages") ? Ids(S("messages")) : new List<int> { I("messageID") };
            foreach (var m in db.Messages.Where(m => ids.Contains(m.Id)))
            {
                if (sender && m.From == me.Id) m.FromDeleted = true;
                if (!sender && m.To == me.Id) m.ToDeleted = true;
            }
            db.Messages.RemoveAll(m => m.FromDeleted && m.ToDeleted);
            db.Save();
            return "1";
        }
        case "restoreGJItems":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.Users.FirstOrDefault(x => x.Udid == S("udid"));
            if (u == null) return "-1";
            return $"2:{u.Stars}:3:{u.Demons}:6:{string.Join(",", u.CompletedLevels)}";
        }
        case "getGJMapPacks":
        {
            if (!Ok(Secret)) return "-1";
            var offset = I("page") * PageSize;
            var page = db.MapPacks.Skip(offset).Take(PageSize).ToList();
            if (page.Count == 0) return "-1";
            var response = string.Join("|", page.Select(m => m.Info())) + "#" + PageInfo(db.MapPacks.Count, offset);
            // 2.011 (onGetMapPacksCompleted): first and last digit of each pack ID, its stars and coins
            return ver >= 21 ? response + "#" + Db.ListHash(page.Select(m => (m.Id, m.Stars, m.Coins))) : response;
        }
        case "getSaveData":
        {
            if (!Ok(Secret)) return "-1";
            var stars = StarList();
            return stars == "" ? "-1" : Db.Wrap(stars);
        }
        case "getGJSongInfo":
        {
            if (!Ok(Secret)) return "-1";
            return SongInfo(I("songID")) ?? "-1";
        }
        case "registerGJAccount":
        {
            if (!Ok(AccountSecret)) return "-1";
            var userName = S("userName");
            if (userName.Length < 3 || userName != Db.Clean(userName)) return "-4";
            if (S("password").Length < 6) return "-8";
            if (db.Accounts.Any(a => a.Name.Equals(userName, StringComparison.OrdinalIgnoreCase))) return "-2";
            if (db.Accounts.Any(a => a.Email.Equals(S("email"), StringComparison.OrdinalIgnoreCase))) return "-3";
            db.Accounts.Add(Account.Create(db.Accounts.Count + 1, userName, S("email"), S("password")));
            db.Save();
            return "1";
        }
        case "loginGJAccount":
        {
            if (!Ok(AccountSecret)) return "-1";
            var a = Login();
            if (a == null) return "-1";
            var u = db.UserFor(S("udid"), a.Name, a.Id);
            db.Save();
            return $"{a.Id},{u.Id}";
        }
        case "backupGJAccount":
        {
            if (!Ok(AccountSecret)) return "-1";
            var a = Login();
            if (a == null) return "-2";
            if (!S("saveData").Contains(';')) return "-1";
            Directory.CreateDirectory(savesDir);
            File.WriteAllText(SavePath(a), S("saveData"), Encoding.Latin1);
            return "1";
        }
        case "syncGJAccount":
        {
            if (!Ok(AccountSecret)) return "-1";
            var a = Login();
            if (a == null) return "-2";
            if (!File.Exists(SavePath(a))) return "-1";
            var save = File.ReadAllText(SavePath(a), Encoding.Latin1);
            // 2.0: "gameData;levelData;gameVersion;binaryVersion;starList;mapPacks" (the client ignores the versions)
            return v20 ? $"{save};20;29;{Db.Wrap(StarList())};{Db.Wrap(string.Join("|", db.MapPacks.Select(m => m.Info())))}" : save;
        }
    }
    Console.WriteLine($"unknown endpoint {name}");
    return "-1";

    // keys read by GJUserMessage::create, seen from `me`: 2/3/6 are the other side
    string MessageInfo(Message m, bool sender, bool withBody)
    {
        var other = UserOf(sender ? m.To : m.From);
        return $"1:{m.Id}:2:{other.AccountId}:3:{other.Id}:4:{m.Subject}:5:{(withBody ? m.Body : "")}:6:{other.Name}:7:{Db.Ago(m.Sent)}"
            + $":8:{(m.Read ? 1 : 0)}:9:{(sender ? 1 : 0)}";
    }
}

// "<levelID>,<stars>,..." for every rated level (getSaveData, sync)
string StarList() => string.Join(",", db.Levels.Where(l => l.Stars > 0).Select(l => $"{l.Id},{l.Stars}"));

// "~|~"-separated keys read by SongInfoObject::create: 1 id, 2 name, 3 artist id, 4 artist, 5 size (MB), 10 url-encoded url.
// Songs are the files in server/songs, named <song ID>.mp3; there is no other source.
string SongInfo(int id)
{
    if (id <= 0) return null;
    var file = Path.Combine(songsDir, $"{id}.mp3");
    if (File.Exists(file))
    {
        var size = (new FileInfo(file).Length / 1048576.0).ToString("0.00", System.Globalization.CultureInfo.InvariantCulture);
        var url = Uri.EscapeDataString($"http://127.0.0.1:7171/songs/{id}.mp3");
        return $"1~|~{id}~|~2~|~Song {id}~|~3~|~0~|~4~|~Local~|~5~|~{size}~|~6~|~~|~10~|~{url}~|~7~|~";
    }
    return null;
}

class Account
{
    public int Id { get; set; }
    public string Name { get; set; } = "";
    public string Email { get; set; } = "";
    public string Salt { get; set; } = "";
    public string Hash { get; set; } = "";
    public bool Mod { get; set; }
    public int MessageSetting { get; set; }
    public int FriendSetting { get; set; }
    public string YouTube { get; set; } = "";
    public List<int> Friends { get; set; } = new();
    public List<int> NewFriends { get; set; } = new(); // friends this account hasn't seen in its list yet
    public List<int> Blocked { get; set; } = new();

    static string HashOf(string password, string salt) =>
        Convert.ToHexString(Rfc2898DeriveBytes.Pbkdf2(password, Convert.FromHexString(salt), 100_000, HashAlgorithmName.SHA256, 32));
    public static Account Create(int id, string name, string email, string password)
    {
        var salt = Convert.ToHexString(RandomNumberGenerator.GetBytes(16));
        return new Account { Id = id, Name = name, Email = email, Salt = salt, Hash = HashOf(password, salt) };
    }
    public bool Check(string password) => CryptographicOperations.FixedTimeEquals(
        Encoding.ASCII.GetBytes(HashOf(password, Salt)), Encoding.ASCII.GetBytes(Hash));

    public void Unfriend(Account other)
    {
        Friends.Remove(other.Id); NewFriends.Remove(other.Id);
        other.Friends.Remove(Id); other.NewFriends.Remove(Id);
    }
}

class User
{
    public int Id { get; set; }
    public string Udid { get; set; } = "";
    public int AccountId { get; set; }
    public string Name { get; set; } = "";
    public int Stars { get; set; }
    public int Demons { get; set; }
    public int Coins { get; set; }
    public int UserCoins { get; set; }
    public int Icon { get; set; }
    public int Color1 { get; set; }
    public int Color2 { get; set; }
    public int IconType { get; set; }
    public int Special { get; set; }
    // 2.0 profile icons, sent by logged-in players with their score
    public int AccIcon { get; set; }
    public int AccShip { get; set; }
    public int AccBall { get; set; }
    public int AccBird { get; set; }
    public int AccDart { get; set; }
    public int AccRobot { get; set; }
    public int AccGlow { get; set; }
    public List<int> CompletedLevels { get; set; } = new();
}

class Level
{
    public int Id { get; set; }
    public string Udid { get; set; } = "";
    public int UserId { get; set; }
    public string Name { get; set; } = "";
    public string Desc { get; set; } = "";
    public string LevelString { get; set; } = "";
    public string Replay { get; set; } = "";
    public int Version { get; set; }
    public int Length { get; set; }
    public int AudioTrack { get; set; }
    public int GameVersion { get; set; }
    public bool Auto { get; set; }
    public int Password { get; set; }
    public int Original { get; set; }
    public bool TwoPlayer { get; set; }
    public int SongId { get; set; }
    public int Objects { get; set; }
    public int Coins { get; set; }
    public bool CoinsVerified { get; set; } // nothing verifies coins; set by hand in data.json
    public int RequestedStars { get; set; }
    public string ExtraString { get; set; } = "";
    public int Downloads { get; set; }
    public int Likes { get; set; }
    public int Dislikes { get; set; }
    public int Ratings { get; set; }
    public int RatingsSum { get; set; }
    public int StarRatings { get; set; }
    public int StarRatingsSum { get; set; }
    public int Stars { get; set; }
    public bool Demon { get; set; }
    public int Featured { get; set; }
    public int Reports { get; set; }
    public DateTime Uploaded { get; set; }
    public DateTime Updated { get; set; }

    // same rule as GJGameLevel::getAverageDifficulty
    public int AvgDifficulty => Ratings > 4 ? (int)MathF.Round((float)RatingsSum / Ratings) : 0;

    // keys read by GJGameLevel::create(CCDictionary*). 1.9 dates use ',' because the client turns it back into ':';
    // 2.0 shows them as "<date>", wants the description base64'd, the password XOR "26364" + base64, and adds 37-39
    public string Info(bool withData, bool v20 = false) =>
        $"1:{Id}:2:{Name}:3:{(v20 ? Db.B64(Desc) : Desc)}:5:{Version}:6:{UserId}:8:{Ratings}:9:{RatingsSum}:10:{Downloads}:11:0:12:{AudioTrack}:13:{GameVersion}" +
        $":14:{Likes}:15:{Length}:16:{Dislikes}:17:{(Demon ? 1 : 0)}:18:{Stars}:19:{Featured}:25:{(Auto ? 1 : 0)}" +
        $":30:{Original}:31:{(TwoPlayer ? 1 : 0)}:35:{SongId}" +
        (v20 ? $":37:{Coins}:38:{(CoinsVerified ? 1 : 0)}:39:{RequestedStars}" : "") +
        (!withData ? "" : v20
            ? $":4:{LevelString}:26:{Replay}:27:{(Password == 0 ? "0" : Db.B64(Db.Xor(Password.ToString(), "26364")))}:28:{Db.Ago(Uploaded)}:29:{Db.Ago(Updated)}:36:{ExtraString}"
            : $":4:{LevelString}:26:{Replay}:27:{Password}:28:{Uploaded:yyyy-MM-dd HH,mm}:29:{Updated:yyyy-MM-dd HH,mm}:36:{ExtraString}");
}

class Comment
{
    public int Id { get; set; }
    public int LevelId { get; set; } // 0 for account comments
    public int AccountId { get; set; } // the profile an account comment is on
    public int UserId { get; set; }
    public string Udid { get; set; } = "";
    public string Text { get; set; } = "";
    public int Likes { get; set; }
    public int Dislikes { get; set; }
    public DateTime Posted { get; set; }
}

class Message
{
    public int Id { get; set; }
    public int From { get; set; }
    public int To { get; set; }
    public string Subject { get; set; } = "";
    public string Body { get; set; } = "";
    public DateTime Sent { get; set; }
    public bool Read { get; set; }
    public bool FromDeleted { get; set; }
    public bool ToDeleted { get; set; }
}

class FriendRequest
{
    public int Id { get; set; }
    public int From { get; set; }
    public int To { get; set; }
    public string Comment { get; set; } = ""; // base64, as sent
    public DateTime Sent { get; set; }
    public bool Read { get; set; }
}

// map packs have no client-side way to be created; add them to data.json by hand
class MapPack
{
    public int Id { get; set; }
    public string Name { get; set; } = "";
    public string Levels { get; set; } = "";
    public int Stars { get; set; }
    public int Coins { get; set; }
    public int Difficulty { get; set; }
    public string Color1 { get; set; } = "255,255,255";
    public string Color2 { get; set; } = "255,255,255";

    // keys read by GJMapPack::create
    public string Info() => $"1:{Id}:2:{Name}:3:{Levels}:4:{Stars}:5:{Coins}:6:{Difficulty}:7:{Color1}:8:{Color2}";
}

class Db
{
    public int LastLevelId { get; set; }
    public int LastCommentId { get; set; }
    public int LastMessageId { get; set; }
    public int LastRequestId { get; set; }
    public List<User> Users { get; set; } = new();
    public List<Level> Levels { get; set; } = new();
    public List<Comment> Comments { get; set; } = new();
    public List<MapPack> MapPacks { get; set; } = new();
    public List<Account> Accounts { get; set; } = new();
    public List<Message> Messages { get; set; } = new();
    public List<FriendRequest> FriendRequests { get; set; } = new();
    string path;

    public static Db Load(string path)
    {
        path = Path.GetFullPath(path);
        var db = File.Exists(path) ? JsonSerializer.Deserialize<Db>(File.ReadAllText(path)) : new Db();
        db.path = path;
        Console.WriteLine($"data: {path}");
        return db;
    }

    public void Save()
    {
        File.WriteAllText(path + ".tmp", JsonSerializer.Serialize(this));
        File.Move(path + ".tmp", path, true);
    }

    // logged in: the account's user (an unlinked user on this udid gets linked); else the udid's unlinked user
    public User UserFor(string udid, string name, int accountId = 0)
    {
        var u = accountId > 0 ? Users.FirstOrDefault(x => x.AccountId == accountId) : null;
        if (udid != "") u ??= Users.FirstOrDefault(x => x.Udid == udid && x.AccountId == 0);
        if (u == null) Users.Add(u = new User { Id = Users.Count + 1, Udid = udid });
        if (accountId > 0) u.AccountId = accountId;
        u.Name = Clean(name);
        return u;
    }

    // strip the response separators so stored text can't break the format
    public static string Clean(string s) => new(s.Where(c => c != ':' && c != '|' && c != '#' && c != '~').ToArray());

    // the client's base64 (ZipUtils, URL-safe alphabet with '=' padding); strings hold raw bytes as Latin1
    public static string B64(string s) => Convert.ToBase64String(Encoding.Latin1.GetBytes(s)).Replace('+', '-').Replace('/', '_');
    public static string UnB64(string s)
    {
        var t = s.Replace('-', '+').Replace('_', '/').TrimEnd('=');
        try { return Encoding.Latin1.GetString(Convert.FromBase64String(t.PadRight(t.Length + (4 - t.Length % 4) % 4, '='))); }
        catch (FormatException) { return s; }
    }
    public static string Xor(string s, string key) => new(s.Select((c, i) => (char)(c ^ key[i % key.Length])).ToArray());

    const string HashSalt = "xI25fpAapCQg"; // what the 2.011 client appends before checking a response hash
    static string Sha1(string s) => Convert.ToHexString(SHA1.HashData(Encoding.Latin1.GetBytes(s))).ToLowerInvariant();

    // GameLevelManager::onDownloadLevelCompleted: 40 chars sampled evenly from the level string (all of it if shorter), salted
    public static string LevelHash(string levelString)
    {
        var seed = levelString;
        if (levelString.Length >= 40)
        {
            var step = (int)((float)levelString.Length / 40.0f);
            seed = new string(Enumerable.Range(0, 40).Select(i => levelString[i * step]).ToArray());
        }
        return Sha1(seed + HashSalt);
    }

    // onGetOnlineLevelsCompleted / onGetMapPacksCompleted: first and last digit of each ID plus two values, salted
    public static string ListHash(IEnumerable<(int id, int a, int b)> items) =>
        Sha1(string.Concat(items.Select(x => { var id = x.id.ToString(); return $"{id[0]}{id[^1]}{x.a}{x.b}"; })) + HashSalt);

    // "<20 chars><gzip + base64><20 chars>", read by onGetLevelSaveDataCompleted and the 2.0 sync; "0" is skipped by the client
    public static string Wrap(string s)
    {
        if (s == "") return "0";
        using var ms = new MemoryStream();
        using (var gz = new GZipStream(ms, CompressionLevel.Optimal)) gz.Write(Encoding.Latin1.GetBytes(s));
        var pad = new string('a', 20);
        return pad + Convert.ToBase64String(ms.ToArray()).Replace('+', '-').Replace('/', '_') + pad;
    }

    // 2.0 shows dates as "<this> ago"
    public static string Ago(DateTime t)
    {
        if (t == default) return "";
        var s = Math.Max(0, (DateTime.Now - t).TotalSeconds);
        var (n, unit) = s < 60 ? (s, "second") : s < 3600 ? (s / 60, "minute") : s < 86400 ? (s / 3600, "hour")
            : s < 2592000 ? (s / 86400, "day") : s < 31536000 ? (s / 2592000, "month") : (s / 31536000, "year");
        var i = Math.Max(1, (int)n);
        return $"{i} {unit}{(i == 1 ? "" : "s")}";
    }
}
