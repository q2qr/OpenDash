// Local level server for the GD decomp (not part of the decompilation).
// Speaks the request/response formats the 1.71-1.93 clients send and parse
// (see GameLevelManager.cpp, GJAccountManager.cpp, MusicDownloadManager.cpp). Run:  dotnet run --project server
// Data lives in server/data.json next to this file, account saves in server/saves/,
// custom songs in server/songs/<id>.mp3 (see getGJSongInfo).
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;

const string Secret = "Wmfd2893gb7";
const string DeleteSecret = "Wmfv2898gc9";
const string AdminSecret = "Wmfx2878gb9";
const string AccountSecret = "Wmfv3899gc9";
const int PageSize = 10;

var dataPath = Path.Combine(AppContext.BaseDirectory, "..", "..", "..", "data.json");
var serverDir = Path.GetDirectoryName(Path.GetFullPath(dataPath))!;
var savesDir = Path.Combine(serverDir, "saves");
var songsDir = Path.Combine(serverDir, "songs");
var http = new HttpClient();
var db = Db.Load(dataPath);
var gate = new object(); // ponytail: one global lock + full JSON rewrite per write; fine for a local server, move to SQLite if it ever gets real traffic

var builder = WebApplication.CreateBuilder(args);
builder.Logging.SetMinimumLevel(LogLevel.Warning);
var app = builder.Build();
app.Urls.Add("http://127.0.0.1:7171");

app.MapGet("/songs/{id:int}.mp3", (int id) =>
{
    var file = Path.Combine(songsDir, $"{id}.mp3");
    return File.Exists(file) ? Results.File(file, "audio/mpeg") : Results.NotFound();
});

// 1.9 adds the 19 suffix to most names and moves accounts under /accounts
app.MapPost("/database/{name}.php", (string name, HttpRequest req) => Serve(name, req));
app.MapPost("/database/accounts/{name}.php", (string name, HttpRequest req) => Serve(name, req));

app.Run();

async Task<IResult> Serve(string name, HttpRequest req)
{
    var v19 = name.EndsWith("19");
    if (v19) name = name[..^2];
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
        try { result = Handle(name, p, v19); }
        catch (Exception e) { Console.WriteLine($"{name}: {e.Message}"); result = "-1"; }
    }
    Console.WriteLine($"{name} -> {(result.Length > 80 ? result[..80] + "..." : result)}");
    return Results.Bytes(Encoding.Latin1.GetBytes(result), "text/html");
}

string Handle(string name, Dictionary<string, string> p, bool v19)
{
    string S(string k) => p.TryGetValue(k, out var v) ? v : "";
    int I(string k) => int.TryParse(S(k), out var v) ? v : 0;
    bool Ok(string secret) => S("secret") == secret;
    // 1.9 identifies by account when logged in, else by udid; neither is authenticated (the client sends no password here)
    bool Owns(int userId) => db.Users.FirstOrDefault(u => u.Id == userId) is { } u
        && (u.Udid == S("udid") || (I("accountID") > 0 && u.AccountId == I("accountID")));
    string UserList(IEnumerable<int> ids) => string.Join("|", ids.Distinct().Select(id => db.Users.FirstOrDefault(x => x.Id == id))
        .Where(u => u != null).Select(u => $"{u!.Id}:{u.Name}:{u.AccountId}"));
    Account Login() => db.Accounts.FirstOrDefault(a => a.Name.Equals(S("userName"), StringComparison.OrdinalIgnoreCase) && a.Check(S("password")));
    string SavePath(Account a) => Path.Combine(savesDir, $"{a.Id}.txt");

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
            level.Desc = Db.Clean(S("levelDesc"));
            level.Version = I("levelVersion");
            level.Length = I("levelLength");
            level.AudioTrack = I("audioTrack");
            level.GameVersion = I("gameVersion");
            level.Auto = I("auto") != 0;
            level.Password = I("password");
            level.LevelString = S("levelString");
            level.Replay = S("levelReplay");
            level.Original = I("original");
            level.TwoPlayer = I("twoPlayer") != 0;
            level.SongId = I("songID");
            level.Objects = I("objects");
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
                case 8: q = q.Where(l => l.Stars > 0).OrderByDescending(l => l.Id); break;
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
            return string.Join("|", page.Select(l => l.Info(false))) + "#" + UserList(page.Select(l => l.UserId)) + songs + $"#{all.Count}:{offset}:{PageSize}";
        }
        case "downloadGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (level == null) return "-1";
            if (I("inc") != 0) { level.Downloads++; db.Save(); }
            return level.Info(true);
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
            else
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
            var rating = I("rating");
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
        case "uploadGJComment":
        {
            if (!Ok(Secret)) return "-1";
            if (db.Levels.All(l => l.Id != I("levelID"))) return "-1";
            var user = db.UserFor(S("udid"), S("userName"), I("accountID"));
            db.Comments.Add(new Comment { Id = ++db.LastCommentId, LevelId = I("levelID"), UserId = user.Id, Udid = S("udid"), Text = Db.Clean(S("comment")) });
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
            int Acc(int userId) => db.Users.FirstOrDefault(x => x.Id == userId)?.AccountId ?? 0;
            return string.Join("|", page.Select(c => $"2~{c.Text}~3~{c.UserId}~4~{c.Likes}~5~{c.Dislikes}~6~{c.Id}~7~0~8~{Acc(c.UserId)}"))
                + "#" + UserList(page.Select(c => c.UserId)) + $"#{all.Count}:{offset}:{PageSize}";
        }
        case "deleteGJComment":
        {
            if (!Ok(Secret)) return "-1";
            var c = db.Comments.FirstOrDefault(x => x.Id == I("commentID"));
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (c == null || !(Owns(c.UserId) || (level != null && Owns(level.UserId)))) return "-1";
            db.Comments.Remove(c);
            db.Save();
            return "1";
        }
        case "updateGJUserScore":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.UserFor(S("udid"), S("userName"), I("accountID"));
            u.Stars = I("stars"); u.Demons = I("demons"); u.Coins = I("coins");
            u.Icon = I("icon"); u.Color1 = I("color1"); u.Color2 = I("color2");
            u.IconType = I("iconType"); u.Special = I("special");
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
            var creators = name == "getGJCreators";
            int Points(User u) => db.Levels.Count(l => l.UserId == u.Id && l.Stars > 0) + db.Levels.Count(l => l.UserId == u.Id && l.Featured > 0);
            var ranked = (creators ? db.Users.Where(u => Points(u) > 0).OrderByDescending(Points)
                                   : db.Users.Where(u => u.Stars > 0).OrderByDescending(u => u.Stars))
                .Select((u, i) => (u, rank: i + 1)).ToList();
            var shown = ranked.Take(100);
            if (!creators && S("type") == "relative")
            {
                var me = ranked.FindIndex(r => r.u.Udid == S("udid") || (I("accountID") > 0 && r.u.AccountId == I("accountID")));
                if (me >= 0) shown = ranked.Skip(Math.Max(0, me - 12)).Take(25);
            }
            var list = shown.Select(r =>
                $"1:{r.u.Name}:2:{r.u.Id}:3:{r.u.Stars}:4:{r.u.Demons}:6:{r.rank}:7:{r.u.Udid}:8:{Points(r.u)}:9:{r.u.Icon}:10:{r.u.Color1}:11:{r.u.Color2}:13:{r.u.Coins}:14:{r.u.IconType}:15:{r.u.Special}:16:{r.u.AccountId}").ToList();
            return list.Count == 0 ? "-1" : string.Join("|", list);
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
            return string.Join("|", page.Select(m => $"1:{m.Id}:2:{m.Name}:3:{m.Levels}:4:{m.Stars}:5:{m.Coins}:6:{m.Difficulty}:7:{m.Color1}:8:{m.Color2}"))
                + $"#{db.MapPacks.Count}:{offset}:{PageSize}";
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
            return File.Exists(SavePath(a)) ? File.ReadAllText(SavePath(a), Encoding.Latin1) : "-1";
        }
    }
    Console.WriteLine($"unknown endpoint {name}");
    return "-1";
}

// "~|~"-separated keys read by SongInfoObject::create: 1 id, 2 name, 3 artist id, 4 artist, 5 size (MB), 10 url-encoded url.
// A file in server/songs wins; otherwise the info is fetched once from boomlings (song ID only) and cached in data.json.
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
    if (db.Songs.TryGetValue(id, out var cached)) return cached;
    try
    {
        var form = new FormUrlEncodedContent(new Dictionary<string, string> { ["songID"] = id.ToString(), ["secret"] = Secret });
        var r = http.PostAsync("http://www.boomlings.com/database/getGJSongInfo.php", form).Result.Content.ReadAsStringAsync().Result;
        if (!r.StartsWith("1~|~")) return null;
        db.Songs[id] = r;
        db.Save();
        return r;
    }
    catch { return null; }
}

class Account
{
    public int Id { get; set; }
    public string Name { get; set; } = "";
    public string Email { get; set; } = "";
    public string Salt { get; set; } = "";
    public string Hash { get; set; } = "";

    static string HashOf(string password, string salt) =>
        Convert.ToHexString(Rfc2898DeriveBytes.Pbkdf2(password, Convert.FromHexString(salt), 100_000, HashAlgorithmName.SHA256, 32));
    public static Account Create(int id, string name, string email, string password)
    {
        var salt = Convert.ToHexString(RandomNumberGenerator.GetBytes(16));
        return new Account { Id = id, Name = name, Email = email, Salt = salt, Hash = HashOf(password, salt) };
    }
    public bool Check(string password) => CryptographicOperations.FixedTimeEquals(
        Encoding.ASCII.GetBytes(HashOf(password, Salt)), Encoding.ASCII.GetBytes(Hash));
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
    public int Icon { get; set; }
    public int Color1 { get; set; }
    public int Color2 { get; set; }
    public int IconType { get; set; }
    public int Special { get; set; }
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

    // keys read by GJGameLevel::create(CCDictionary*); dates use ',' because the client turns it back into ':'
    public string Info(bool withData) =>
        $"1:{Id}:2:{Name}:3:{Desc}:5:{Version}:6:{UserId}:8:{Ratings}:9:{RatingsSum}:10:{Downloads}:11:0:12:{AudioTrack}:13:{GameVersion}" +
        $":14:{Likes}:15:{Length}:16:{Dislikes}:17:{(Demon ? 1 : 0)}:18:{Stars}:19:{Featured}:25:{(Auto ? 1 : 0)}" +
        $":30:{Original}:31:{(TwoPlayer ? 1 : 0)}:35:{SongId}" +
        (withData ? $":4:{LevelString}:26:{Replay}:27:{Password}:28:{Uploaded:yyyy-MM-dd HH,mm}:29:{Updated:yyyy-MM-dd HH,mm}:36:{ExtraString}" : "");
}

class Comment
{
    public int Id { get; set; }
    public int LevelId { get; set; }
    public int UserId { get; set; }
    public string Udid { get; set; } = "";
    public string Text { get; set; } = "";
    public int Likes { get; set; }
    public int Dislikes { get; set; }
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
}

class Db
{
    public int LastLevelId { get; set; }
    public int LastCommentId { get; set; }
    public List<User> Users { get; set; } = new();
    public List<Level> Levels { get; set; } = new();
    public List<Comment> Comments { get; set; } = new();
    public List<MapPack> MapPacks { get; set; } = new();
    public List<Account> Accounts { get; set; } = new();
    public Dictionary<int, string> Songs { get; set; } = new();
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
        u ??= Users.FirstOrDefault(x => x.Udid == udid && x.AccountId == 0);
        if (u == null) Users.Add(u = new User { Id = Users.Count + 1, Udid = udid });
        if (accountId > 0) u.AccountId = accountId;
        u.Name = Clean(name);
        return u;
    }

    // strip the response separators so stored text can't break the format
    public static string Clean(string s) => new(s.Where(c => c != ':' && c != '|' && c != '#' && c != '~').ToArray());
}
