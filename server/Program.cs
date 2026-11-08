// Local level server for the GD 1.71 decomp (not part of the decompilation).
// Speaks the exact request/response format the 1.71 client sends and parses
// (see GameLevelManager.cpp). Run:  dotnet run --project server
// Data lives in server/data.json next to this file.
using System.Text;
using System.Text.Json;

const string Secret = "Wmfd2893gb7";
const string DeleteSecret = "Wmfv2898gc9";
const string AdminSecret = "Wmfx2878gb9";
const int PageSize = 10;

var dataPath = Path.Combine(AppContext.BaseDirectory, "..", "..", "..", "data.json");
var db = Db.Load(dataPath);
var gate = new object(); // ponytail: one global lock + full JSON rewrite per write; fine for a local server, move to SQLite if it ever gets real traffic

var builder = WebApplication.CreateBuilder(args);
builder.Logging.SetMinimumLevel(LogLevel.Warning);
var app = builder.Build();
app.Urls.Add("http://127.0.0.1:7171");

app.MapPost("/database/{name}.php", async (string name, HttpRequest req) =>
{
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
        try { result = Handle(name, p); }
        catch (Exception e) { Console.WriteLine($"{name}: {e.Message}"); result = "-1"; }
    }
    Console.WriteLine($"{name} -> {(result.Length > 80 ? result[..80] + "..." : result)}");
    return Results.Bytes(Encoding.Latin1.GetBytes(result), "text/html");
});

app.Run();

string Handle(string name, Dictionary<string, string> p)
{
    string S(string k) => p.TryGetValue(k, out var v) ? v : "";
    int I(string k) => int.TryParse(S(k), out var v) ? v : 0;
    bool Ok(string secret) => S("secret") == secret;

    switch (name)
    {
        case "uploadGJLevel":
        {
            if (!Ok(Secret)) return "-1";
            var user = db.UserFor(S("udid"), S("userName"));
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID") && l.Udid == S("udid"));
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
            var users = page.Select(l => l.UserId).Distinct().Select(u => $"{u}:{db.Users.FirstOrDefault(x => x.Id == u)?.Name ?? "-"}");
            return string.Join("|", page.Select(l => l.Info(false))) + "#" + string.Join("|", users) + $"#{all.Count}:{offset}:{PageSize}";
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
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID") && l.Udid == S("udid"));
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
            var user = db.UserFor(S("udid"), S("userName"));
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
            var users = page.Select(c => c.UserId).Distinct().Select(u => $"{u}:{db.Users.FirstOrDefault(x => x.Id == u)?.Name ?? "-"}");
            return string.Join("|", page.Select(c => $"2~{c.Text}~3~{c.UserId}~4~{c.Likes}~5~{c.Dislikes}~6~{c.Id}~7~0"))
                + "#" + string.Join("|", users) + $"#{all.Count}:{offset}:{PageSize}";
        }
        case "deleteGJComment":
        {
            if (!Ok(Secret)) return "-1";
            var c = db.Comments.FirstOrDefault(x => x.Id == I("commentID"));
            var level = db.Levels.FirstOrDefault(l => l.Id == I("levelID"));
            if (c == null || (c.Udid != S("udid") && level?.Udid != S("udid"))) return "-1";
            db.Comments.Remove(c);
            db.Save();
            return "1";
        }
        case "updateGJUserScore":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.UserFor(S("udid"), S("userName"));
            u.Stars = I("stars"); u.Demons = I("demons"); u.Coins = I("coins");
            u.Icon = I("icon"); u.Color1 = I("color1"); u.Color2 = I("color2");
            u.IconType = I("iconType"); u.Special = I("special");
            db.Save();
            return u.Id.ToString();
        }
        case "submitGJUserInfo":
        {
            if (!Ok(Secret)) return "-1";
            var u = db.Users.FirstOrDefault(x => x.Udid == S("udid"));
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
                var me = ranked.FindIndex(r => r.u.Udid == S("udid"));
                if (me >= 0) shown = ranked.Skip(Math.Max(0, me - 12)).Take(25);
            }
            var list = shown.Select(r =>
                $"1:{r.u.Name}:2:{r.u.Id}:3:{r.u.Stars}:4:{r.u.Demons}:6:{r.rank}:7:{r.u.Udid}:8:{Points(r.u)}:9:{r.u.Icon}:10:{r.u.Color1}:11:{r.u.Color2}:13:{r.u.Coins}:14:{r.u.IconType}:15:{r.u.Special}").ToList();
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
    }
    Console.WriteLine($"unknown endpoint {name}");
    return "-1";
}

class User
{
    public int Id { get; set; }
    public string Udid { get; set; } = "";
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
        (withData ? $":4:{LevelString}:26:{Replay}:27:{Password}:28:{Uploaded:yyyy-MM-dd HH,mm}:29:{Updated:yyyy-MM-dd HH,mm}" : "");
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

    public User UserFor(string udid, string name)
    {
        var u = Users.FirstOrDefault(x => x.Udid == udid);
        if (u == null) Users.Add(u = new User { Id = Users.Count + 1, Udid = udid });
        u.Name = Clean(name);
        return u;
    }

    // strip the response separators so stored text can't break the format
    public static string Clean(string s) => new(s.Where(c => c != ':' && c != '|' && c != '#' && c != '~').ToArray());
}
