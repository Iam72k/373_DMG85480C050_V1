// 按 out/layout.json 写 DGUS 工程的页面文件（TFT/<背景图>.jpg.tft）和 DWprj.hmi 的 [IMG] 段
// 直接调用 DGUS 安装目录里的 DwinTerminal.dll，生成的文件和在 DGUS 软件里手画的一样，可以继续在 DGUS 里编辑。
// 编译运行见 make_all.sh。取自旧工程 373_DMG85480C050_03WTRZ07A_PROJECT/tools/dgus_home/make_dgus.cs
using System;
using System.Collections;
using System.Collections.Generic;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.Serialization.Formatters.Binary;
using System.Text;
using System.Web.Script.Serialization;
using BizDraw.Core;
using BizDraw.Objects;
using BizDraw.ConfigShow;
using BizDraw.ConfigInput;

static class MakeDgus
{
    const string DGUS = @"E:\work_soft\DGUS_V7651软件\DGUS_V7651";
    // 库号从 layout.json 的 libs 读（定义在 libs.mjs，都在 Flash 前 16MB，原因见那里）
    static int ICON_LIB;                            // 首页图标库（没写 lib 的控件用它）
    static Dictionary<int, string> LIB_FILES = new Dictionary<int, string>();   // 库号 → ICL 文件名（libs.mjs 的 LIB_FILE）

    static int Main(string[] args)
    {
        AppDomain.CurrentDomain.AssemblyResolve += (s, e) =>
        {
            var n = new AssemblyName(e.Name).Name;
            foreach (var x in new[] { ".dll", ".exe" }) { var p = Path.Combine(DGUS, n + x); if (File.Exists(p)) return Assembly.LoadFrom(p); }
            return null;
        };
        return Run(args[0], args[1]);
    }

    static int Run(string prj, string layoutPath)
    {
        var L = (Dictionary<string, object>)new JavaScriptSerializer { MaxJsonLength = int.MaxValue }.DeserializeObject(File.ReadAllText(layoutPath, Encoding.UTF8));
        if (!L.ContainsKey("libs") || !L.ContainsKey("libFiles")) { Console.WriteLine("layout.json 里没有 libs / libFiles，先跑 node home_dgus.mjs"); return 1; }
        ICON_LIB = I(((Dictionary<string, object>)L["libs"])["home"]);
        foreach (var kv in (Dictionary<string, object>)L["libFiles"]) LIB_FILES[int.Parse(kv.Key)] = (string)kv.Value;
        // 图标预览图：键 = 库号 × 100000 + 图标 ID（各库序号会重叠，所以带上库号）
        var icons = ((object[])L["icons"]).Cast<Dictionary<string, object>>().ToDictionary(i => (i.ContainsKey("lib") ? I(i["lib"]) : ICON_LIB) * 100000 + I(i["id"]), i => Path.Combine(prj, (string)i["file"]));
        string tftDir = Path.Combine(prj, "TFT");
        Directory.CreateDirectory(tftDir);
        // 页面模板：基础工程里 DGUS 新建的空白页（保留工程默认的页面设置），存在 tools/html_export/page_template.tft（layout.json 所在 work 目录的上一级）
        byte[] tpl = File.ReadAllBytes(Path.Combine(Path.GetDirectoryName(Path.GetFullPath(layoutPath)), "..", "page_template.tft"));

        var imgs = new List<string>();
        foreach (Dictionary<string, object> pg in (object[])L["pages"])
        {
            int id = I(pg["id"]);
            string file = (string)pg["file"] + ".jpg";
            imgs.Add(id.ToString("00") + "=" + file);
            Document doc;
            using (var ms = new MemoryStream(tpl)) doc = (Document)new BinaryFormatter().Deserialize(ms);
            doc.ImageIndex = (ushort)id;
            doc.Items.Clear();
            int n = 0, nShow = 0, nKey = 0;
            // 绘制顺序：DGUS 生成 14ShowFile 时把控件列表倒过来写，屏按文件顺序绘制，后画的盖在上面。
            // GraphicsList.Add 插在列表最前面，所以按 layout 顺序依次 Add：列表第一个 = layout 最后一个（提示条），
            // 生成后它排在文件最后、最后绘制，盖在所有图标上面。
            var ctrls = ((object[])pg["controls"]).Cast<Dictionary<string, object>>().ToList();
            var objs = new List<DrawRectangle>();
            foreach (var c in ctrls)
            {
                string t = (string)c["type"];
                DrawRectangle r;
                if (t == "icon") { r = MakeIcon(c, icons); nShow++; }
                else if (t == "art") { r = MakeArt(c, icons); nShow++; }
                else { r = MakeKey(c); nKey++; }
                r.nBianhao = n++;
                objs.Add(r);
            }
            foreach (var o in objs) doc.Items.Add(o);
            string outp = Path.Combine(tftDir, file + ".tft");
            using (var f = File.Create(outp)) new BinaryFormatter().Serialize(f, doc);
            Console.WriteLine("页面 {0} {1}: 显示 {2} 个, 触控 {3} 个 -> {4}", id, file, nShow, nKey, Path.GetFileName(outp));
            if (doc.Items.Count > 0 && ((DrawRectangle)doc.Items[0]).nBianhao != n - 1) Console.WriteLine("  注意：列表顺序和预期相反");
        }

        // DWprj.hmi：[IMG] 段列出全部背景图（GBK 编码，和 DGUS 软件一致）
        var gbk = Encoding.GetEncoding(936);
        string hmi = Path.Combine(prj, "DWprj.hmi");
        var lines = File.ReadAllLines(hmi, gbk).ToList();
        int k = lines.FindIndex(x => x.Trim() == "[IMG]");
        if (k < 0) { lines.Add("[IMG]"); k = lines.Count - 1; }   // 新建的工程还没有 [IMG] 段
        int end = k + 1; while (end < lines.Count && !lines[end].StartsWith("[")) end++;
        lines.RemoveRange(k + 1, end - k - 1);
        lines.InsertRange(k + 1, imgs);
        File.WriteAllText(hmi, string.Join("\r\n", lines) + "\r\n", gbk);
        Console.WriteLine("DWprj.hmi [IMG] 已更新: " + imgs.Count + " 页");
        return 0;
    }

    static int I(object o) { return Convert.ToInt32(o); }
    static Cpoint Pt(int x, int y) { return new Cpoint { X = (ushort)x, Y = (ushort)y }; }
    static string Hex(int v) { return v.ToString("X4"); }

    static DrawRectangle NewRect(int x, int y, int w, int h, int type13, object cfg, string preview)
    {
        var r = new DrawRectangle(x, y, w, h);
        r.f13Type = type13;
        r.ScreenSize = new Point(480, 854);
        if (preview != null) r.Cutfile = preview;
        r.ConfigObject = cfg;
        r.Rectangle = new Rectangle(x, y, w, h);     // 挂 ConfigObject 时 DGUS 会把框重置成 10×10，这里恢复真实尺寸
        return r;
    }

    // 变量图标
    static int Lib(Dictionary<string, object> c) { return c.ContainsKey("lib") ? I(c["lib"]) : ICON_LIB; }   // 没写库号的是首页控件
    // 库号 → 库文件名（界面、机型库按语言分库，文件名表从 layout.json 的 libFiles 来）
    static string LibFile(Dictionary<string, object> c)
    {
        int l = Lib(c);
        if (LIB_FILES.ContainsKey(l)) return LIB_FILES[l];
        throw new Exception("未知图标库号 " + l + "（控件 " + c["name"] + "）");
    }

    static DrawRectangle MakeIcon(Dictionary<string, object> c, Dictionary<int, string> icons)
    {
        int x = I(c["x"]), y = I(c["y"]), w = I(c["w"]), h = I(c["h"]);
        var s = new IconShow();
        s.Var_Point = (ushort)I(c["vp"]);
        s.VarStrPoint = Hex(I(c["vp"]));
        s.Var_Position = Pt(x, y);
        s.VarDis_Positon = x + "," + y;
        s.V_Min = (ushort)I(c["vmin"]); s.V_Max = (ushort)I(c["vmax"]);
        s.Icon_Min = (ushort)I(c["imin"]); s.Icon_Max = (ushort)I(c["imax"]);
        s.Icon_lib = (byte)Lib(c);
        s.Mode = (byte)I(c["mode"]);                // 0 透明（提示条，黑色滤掉） 1 显示背景
        s.BackMode = 0;                              // 覆盖背景图片
        if (I(c["mode"]) == 0) s.Filter_Set = 0x20;  // 提示条：只滤掉接近纯黑的像素
        s.VarDescAddress = "FFFF";
        s.ICOFileName = LibFile(c);
        s.Var_Name = (string)c["name"];
        s.SetPosition(new Rectangle(x, y, w, h));
        return NewRect(x, y, w, h, 100, s, icons[Lib(c) * 100000 + I(c["imin"])]);
    }

    // 艺术字变量
    static DrawRectangle MakeArt(Dictionary<string, object> c, Dictionary<int, string> icons)
    {
        int x = I(c["x"]), y = I(c["y"]), cw = I(c["cw"]), ch = I(c["ch"]), nint = I(c["nint"]);
        var s = new ArtTextShow();
        s.Var_Point = (ushort)I(c["vp"]);
        s.VarStrPoint = Hex(I(c["vp"]));
        s.Var_Position = Pt(x, y);
        s.DisPositon = x + "," + y;
        s.Icon0 = (ushort)I(c["icon0"]);
        s.Icon_lib = (byte)Lib(c);
        s.Icon_Mod = 1;                              // 显示背景
        s.N_Int = (byte)nint;
        s.N_Dot = (byte)I(c["ndot"]);
        s.TxtAlign = (byte)I(c["align"]);            // 0 左对齐 1 右对齐 2 居中
        s.isShow0 = (bool)c["show0"];                // 是否显示无效 0
        s.VarType = (byte)I(c["vtype"]);             // 5 = 无符号整数（2 字节）
        s.BackMode = 0;
        s.VarDescAddress = "FFFF";
        s.ICOFileName = LibFile(c);
        s.Var_Name = (string)c["name"];
        s.SetPosition(new Rectangle(x, y, cw * nint, ch));
        return NewRect(x, y, cw * nint, ch, 103, s, icons[Lib(c) * 100000 + I(c["icon0"])]);
    }

    // 按键返回：按下把键码按字写入 VP，不换页，由 OS 处理
    static DrawRectangle MakeKey(Dictionary<string, object> c)
    {
        int x1 = I(c["x1"]), y1 = I(c["y1"]), x2 = I(c["x2"]), y2 = I(c["y2"]);
        int code = I(c["code"]);
        var k = new KeyCodeReturn();
        k.Var_Name = (string)c["name"];
        k.Var_Point = 0x1000;
        k.VarStrPoint = "1000";
        k.VP_Mode = 0;                               // 按字写入变量
        k.Key_Code = (ushort)code;
        k.KeyValue = Hex(code);
        k.BaseTouch = false;
        k.AreaStart = Pt(x1, y1);
        k.AreaEnd = Pt(x2, y2);
        k.Touch_Area = x1 + "," + y1 + "," + x2 + "," + y2;
        k.Pic_Next = -1;                             // 不切换页面
        k.Pic_On = -1;                               // 无按压效果
        return NewRect(x1, y1, x2 - x1, y2 - y1, 7, k, null);
    }
}
