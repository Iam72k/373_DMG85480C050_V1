using System; using System.IO; using System.Reflection; using System.Linq; using System.Text;
// 作业文件（UTF-8）：第一行 "out=<icl路径>"，其余每行 "<图标ID>\t<jpg路径>"
public class StartupHook {
  public static void Initialize(){
    var log = new StringBuilder(); int code = 0;
    try{
      var job = File.ReadAllLines(Environment.GetEnvironmentVariable("ICL_JOB"), Encoding.UTF8);
      var asm = Assembly.LoadFrom(Path.Combine(AppContext.BaseDirectory,"ICLGenerator.dll"));
      var t = asm.GetType("DGUSCommon.Tools.IclFileBuilder");
      string outp = null; var items = new System.Collections.Generic.List<Tuple<ushort,string>>();
      foreach(var l in job){ if(l.Trim()=="") continue; if(l.StartsWith("out=")) outp=l.Substring(4); else { var p=l.Split('\t'); items.Add(Tuple.Create(ushort.Parse(p[0]),p[1])); } }
      ushort max = items.Max(x=>x.Item1);
      var b = Activator.CreateInstance(t, new object[]{ max, (byte)0 });
      var add = t.GetMethod("AddFile", new[]{typeof(ushort),typeof(string)});
      foreach(var it in items){ var r=(int)add.Invoke(b,new object[]{it.Item1,it.Item2}); if(r!=0){ log.AppendLine("AddFile "+it.Item1+" ret "+r); code=2; } }
      var save = t.GetMethod("Save", new[]{typeof(string)});
      var rs = (int)save.Invoke(b,new object[]{outp}); log.AppendLine("Save ret "+rs+" icons "+items.Count+" max "+max); if(rs!=0) code=3;
    }catch(Exception ex){ log.AppendLine("ERR "+ex); code=1; }
    File.WriteAllText(Environment.GetEnvironmentVariable("ICL_JOB")+".log", log.ToString(), Encoding.UTF8);
    Environment.Exit(code);
  }
}
