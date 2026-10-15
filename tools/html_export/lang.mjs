/*
 * lang.mjs —— 界面语言
 *
 * 语言序号 = K20 - 1：0 中文、1 英文，2、3 预留给以后的两种语言（空间已留好，见下面 LANG_SLOTS）。
 * 原型（经典面板风格版）只做了中文，其他语言在渲染时把页面里的中文替换掉，原型文件不动。
 * 英文用词：首页沿用旧 v2 原型（373_DMG85480C050_03WTRZ07A_PROJECT/UI素材/v2/界面原型_v2.html 的 tr()），
 * v2 只翻译了首页，其余 20 页（ui 表）是新翻译；参数名、参数说明用参数表 readme.txt 里的英文列（params.mjs）。
 *
 * 每种语言两张表：
 *   map  首页用（gen_home.mjs），首页素材已经逐像素核对过，不要随便往里加词
 *   ui   首页以外的页面用（ui_engine.mjs），替换时 ui 表在前、map 表在后
 * 替换规则：文字节点里按子串替换，长的先换（langJs 里自动按长度排序），
 * 所以整句写成一条最稳；"步距"、"模拟"这类带数字的动态文字写成短词条。
 * 漏译检查：node collect_text.mjs 会列出替换后仍含中文的文字（work/ui/text_miss.json）。
 *
 * 加第 3 种语言：在 LANGS 里加一项（code、tag、map、ui、toasts），
 * 重新 make_all.sh；OS 里把 lang.h 的 LANG_AVAILABLE 改成 3，参数 K20 上限改成 3。
 */

/* 预留的语言数：页号、图标序号都按 4 种语言分段 */
export const LANG_SLOTS = 4;

/* 首页提示条顺序和 home.h 的 TOAST_xxx 编号一致 */
const ZH_TOASTS = [
  '对孔需要先准备',
  '已准备：当前状态此按键无效',
  '请先准备再进入计件设置',
  '已准备，允许运行',
  '已取消准备',
  '主控运行中，面板部分功能锁定，\n按准备键取消准备(当前运行结束生效)',      /* \n：手动换行（提示条样式是 pre-line） */
  '磨合运行中，无效动作',
  '磨合状态(主控未运行)，面板部分功能锁定；\n按准备键取消准备(当前运行结束生效)',
  '磨合状态(主控运行中)，面板部分功能锁定；\n按准备键取消准备(当前运行结束生效)',
  '机器寻找初始位置中',                    /* 上电寻找初始位置期间一直显示，首页锁定（2026-10-14） */
  '机器未在初始位置，请重新上电'           /* 收到 D0 应答 2 秒后 C2 仍报不在初始位置；之后按准备键也提示（2026-10-14） */
];

/* 其余 20 页的英文（中文 → 英文）。按页面分组只是为了好查，替换时不分页 */
const EN_UI = [
  /* ---- 页面标题、通用按键 ---- */
  ['功能菜单', 'Menu'], ['花样选择', 'Patterns'], ['花样编辑', 'Edit pattern'], ['编辑此花样', 'Edit pattern'],
  ['加固缝设置', 'Tacking'], ['加固缝', 'Tacking'], ['计件设置', 'Counter'], ['系统设置', 'System'],
  ['监控', 'Monitor'], ['版本信息', 'Version'], ['系统调试', 'Debug'], ['踏板参数设定', 'Pedal settings'],
  ['电机角度测试', 'Motor angle test'], ['动作测试', 'Action test'], ['原点设置', 'Origin settings'],
  ['恢复出厂设置', 'Factory reset'], ['恢复出厂', 'Factory reset'], ['计件报警', 'Counter alarm'],
  ['上一页', 'Prev'], ['下一页', 'Next'], ['保存并返回', 'Save & back'], ['保存', 'Save'],
  ['确认重置', 'Confirm reset'], ['确认', 'OK'], ['取消', 'Cancel'], ['使用', 'Use'],
  ['恢复默认', 'Default'], ['只读', 'Read only'], ['增加', 'Increase'], ['减少', 'Decrease'],
  ['启动', 'Start'], ['停止', 'Stop'], ['清零', 'Clear'], ['关闭', 'Off'],
  /* ---- 功能菜单 ---- */
  ['钉扣花型', 'Button patterns'], ['快捷设置', 'Quick settings'], ['操作员参数', 'Operator params'],
  ['所有参数（一级 + 二级）', 'All params (L1 + L2)'], ['技术员 · 需密码', 'Technician · password'],
  ['隐藏参数 · 需密码', 'Hidden · password'], ['语言 · 音量 · 亮度', 'Lang · volume · LCD'],
  ['速度 · 电压', 'Speed · voltage'], ['面板 / 主控 / 步进', 'Panel / main / stepper'],
  ['踏板 · 测试 · 原点', 'Pedal · test · origin'], ['结束重针', 'End re-stitch'], ['维护', 'Maintenance'],
  ['参数', 'Params'],
  /* ---- 花样形状（13 种） ---- */
  ['< 形', '< shape'], ['> 形', '> shape'], ['Z 形', 'Z shape'], ['コ 形', 'コ shape'],
  ['三眼竖', '3-hole vert.'], ['二眼横', '2-hole horiz.'], ['二眼竖', '2-hole vert.'], ['三角', 'Triangle'],
  ['交叉加边', 'Cross + edge'], ['交叉', 'Cross'], ['双横', 'Double horiz.'], ['右斜线', 'Right slash'], ['左斜线', 'Left slash'],
  /* ---- 花样编辑、对孔 ---- */
  ['X 尺寸缩放', 'X scale'], ['Y 尺寸缩放', 'Y scale'], ['X 原点位置', 'X origin'], ['Y 原点位置', 'Y origin'],
  ['X 轴补偿', 'X comp.'], ['Y 轴补偿', 'Y comp.'], ['X 间距', 'X spacing'], ['Y 间距', 'Y spacing'],
  ['东昂机型只显示前 4 项', 'A608 shows the first 4 only'], ['对孔模式', 'Align mode'],
  ['速度', 'Speed'], ['针数', 'Stitches'], ['步距', 'step'],
  /* ---- 参数列表、参数修改、密码 ---- */
  ['一级参数', 'Level 1 params'], ['二级参数', 'Level 2 params'], ['三级参数', 'Level 3 params'],
  ['超出范围，保存时按上下限处理', 'Out of range, limited on save'],
  ['系统密码只读，不可在此修改', 'System password is read only'],
  ['请输入 4 位密码', 'Enter 4-digit password'], ['密码错误，请重新输入', 'Wrong password, try again'],
  ['当前值', 'Value'], ['默认', 'default'], ['没有修改过的参数', 'No modified parameters'],
  /* ---- 加固缝、计件 ---- */
  ['前加固缝', 'Front tack'], ['后加固缝', 'Back tack'], ['P112 后加固针数', 'P112 back tack'],
  ['当前计件', 'Current count'], ['计件计数', 'Piece count'], ['计件设定值', 'Count target'], ['计件值', 'Count'],
  ['计件模式 P28', 'Count mode P28'], ['计件倍率', 'Count ratio'], ['计数加减方式', 'Count +/- mode'],
  ['计件加', 'Count +'], ['计件减', 'Count -'], ['循环加', 'Count up'], ['循环减', 'Count down'],
  ['P19 · 0 只减 / 1 可加减', 'P19 · 0 down only / 1 up & down'],   /* 计件页这一行说明区窄，本来就折两行； （不换行空格）让"1 up & down"整体换到第二行，不把"1"留在行尾（2026-10-07） */
  ['0 只减 / 1 可加减', '0 down only / 1 up & down'],
  ['P26 · ×0.1 秒', 'P26 · ×0.1 s'], ['目标', 'Target'],
  ['减计件到零，请重置计件数', 'Count reached 0, reset the counter'], ['一次缝纫完成', 'Cycle done'],
  ['复位并返回首页', 'Reset & home'],
  /* ---- 系统设置 ---- */
  ['中英文切换', 'Chinese / English'], ['语言', 'Language'], ['中文', 'Chinese'], ['英文', 'English'],
  ['语音音量', 'Voice volume'], ['屏幕亮度', 'LCD brightness'], ['LED 灯亮度', 'LED brightness'],
  ['0 禁用 / 1 启用', '0 off / 1 on'],
  /* ---- 监控、版本 ---- */
  ['主轴速度 rpm', 'Spindle speed rpm'], ['母线电压', 'Bus voltage'], ['踏板电压', 'Pedal voltage'],
  ['主控状态字', 'Controller status'], ['允许运行', 'Run enabled'], ['禁止运行', 'Run disabled'], ['运行中', 'Running'],
  ['本机程序', 'Panel FW'], ['主控程序', 'Controller FW'], ['步进程序', 'Stepper FW'], ['主轴型号', 'Spindle model'],
  ['步进扩展板', 'Stepper board'], ['操作面板', 'Panel'],
  ['主轴番号为 0 时显示 399', 'Shows 399 when spindle no. is 0'],
  ['步进番号为 0 时显示默认值', 'Shows default when stepper no. is 0'],
  ['主控未上报时不显示', 'Blank until controller reports'],
  /* ---- 系统调试、踏板、角度、动作、原点 ---- */
  ['停针参数调整（1-TZ）、装机调试（7-ZJ）原程序已隐藏', 'Needle stop (1-TZ) and install test (7-ZJ) hidden as original'],
  ['自动磨合（老化）', 'Auto run-in (aging)'], ['磨合运行', 'Run-in'], ['运行间隔', 'Run interval'],
  ['实时踏板电压', 'Live pedal voltage'], ['采样 4 个踏板位置电压 · P123 ~ P126', 'Sample 4 pedal positions · P123 ~ P126'],
  ['采样', 'Sample'], ['模拟', 'Sim'], ['下踩一档', 'Press step 1'], ['下踩最大', 'Press max'],
  ['倒踩最大', 'Heel max'], ['平衡位置', 'Neutral'],
  ['电机初始角度（结果写入 P33）', 'Motor initial angle (to P33)'], ['按"启动"开始角度测试', 'Press "Start" to test'],
  ['正在测试电机角度…', 'Testing motor angle…'], ['上停针角度', 'Up stop angle'], ['结果写入 P33', 'result to P33'],
  ['剪刀动作测试', 'Trimmer test'], ['拨线动作测试', 'Wiper test'],
  ['检查剪线电磁铁动作', 'Check trimmer solenoid'], ['检查拨线电磁铁动作', 'Check wiper solenoid'],
  ['触发一次（D0 = 5）', 'Trigger once (D0 = 5)'], ['触发一次（D0 = 6）', 'Trigger once (D0 = 6)'], ['触发一次', 'Trigger once'], ['每按一次触发一次', 'one per press'], ['初始位置', 'Initial pos.'],
  ['全局 X 原点偏移', 'Global X origin offset'], ['全局 Y 原点偏移', 'Global Y origin offset'],
  ['压脚动作行程', 'Presser stroke'], ['放压脚落点', 'Presser drop point'],
  /* ---- 恢复出厂 ---- */
  ['恢复全部参数为出厂值', 'Restore all parameters to factory'], ['参数恢复默认', 'Params to default'],
  ['参数 P1 ~ P250 恢复默认，计件计数清零，并重新下发 A1、B1 和加固缝针数。',
   'P1 ~ P250 back to default, count cleared, A1, B1 and tack stitches resent.'],
  ['花样数据不恢复', 'Pattern data is kept'],
  /* ---- 故障 ---- */
  ['电机未找到原点', 'motor home not found'], ['电机电流采样故障', 'motor current sense fault'],
  ['电机硬件过流保护', 'motor HW overcurrent'], ['电机超过最大行程', 'motor over max travel'],
  ['电机找原点失败', 'motor homing failed'], ['电机硬件过流', 'motor HW overcurrent'],
  ['电机软件过流', 'motor SW overcurrent'], ['电机过载', 'motor overload'], ['X 电机堵转', 'X motor stalled'], ['Y 电机堵转', 'Y motor stalled'], ['Z 电机堵转', 'Z motor stalled'],
  ['电机堵转', 'Motor stalled'],   /* E-04 单独的"电机堵转"（原 GD 英文 Motor stalling）；X/Y/Z 三条写成整句，长的先换，不会被它拆开 */
  ['主电机硬件过流保护', 'Main motor HW overcurrent'], ['主控检测到电源关闭', 'Controller detected power off'],
  ['剪刀未复位', 'Trimmer not reset'], ['找不到停针位', 'Needle stop not found'],
  ['抬压脚位置未到位', 'Presser lift not in place'], ['操作盒通讯故障', 'Panel comm. fault'],
  ['步进扩展板通信故障', 'Stepper board comm. fault'], ['步进通讯故障', 'Stepper comm. fault'],
  ['系统故障', 'System fault'], ['未定义故障', 'Undefined fault'], ['脚踏板信号错误', 'Pedal signal error'],
  ['电源关闭', 'Power off'], ['由主控上报（C2 故障码）', 'Reported by controller (C2)'],
  ['面板重发 10 次无应答，需重新上电', 'No reply after 10 retries, power cycle'],
  ['清除故障（D1 = 0）', 'Clear fault (D1 = 0)'],
  /* ---- 全局提示条（和 ui_spec.mjs 的 toast.states 一一对应） ---- */
  ['请先准备再进入计件设置', 'Press Ready before counter settings'],
  ['请先取消准备再进入参数设置', 'Cancel Ready before parameter settings'],
  ['请先取消准备再进入系统调试', 'Cancel Ready before system debug'], ['请先取消准备再恢复出厂', 'Cancel Ready before factory reset'],
  ['请准备后再进行磨合', 'Press Ready before run-in'], ['磨合运行中，无效动作', 'Run-in active, action disabled'], ['主控运行中，面板部分功能锁定', 'Machine running, panel partly locked'],
  ['请先开启前加固缝', 'Turn on front tack first'], ['请先开启后加固缝', 'Turn on back tack first'],
  ['花样已保存', 'Pattern saved'], ['已保存', 'Saved'], ['已恢复出厂', 'Factory reset done'], ['已触发', 'Triggered'],
  ['压脚 / 对孔', 'Presser / align'], ['通讯故障需重新上电', 'Comm. fault, power cycle'],
  ['当前设置只能减计件', 'Count can only be decreased'],
  ['机器未在初始位置，请重新上电', 'Not at home position, please power cycle'],
  /* ---- 原型 PAR 里的参数名（参数表英文列，缩短） ---- */
  ['最大缝纫速度', 'Max sewing speed'], ['最低转速', 'Min speed'], ['慢启动设定', 'Slow start'],
  ['慢启动速度', 'Slow start speed'], ['慢启动针数', 'Slow start stitches'], ['扫线', 'Wiper']
];

export const LANGS = [
  { code: 'zh', tag: '', map: [], ui: [], toasts: ZH_TOASTS },
  { code: 'en', tag: '_EN',
    /* 首页界面文字：中文 → 英文（按文字节点里的子串替换，长的放前面） */
    map: [
      ['花样设置', 'Patterns'],
      ['缝纫速度', 'Sewing speed'],
      ['对孔', 'Align holes'],
      ['计件', 'Counter'],
      ['针数', 'Stitches'],
      ['调整', 'Adjust'],
      ['菜单', 'Menu']
    ],
    ui: EN_UI,
    toasts: [
      'Press Ready before hole alignment',
      'Ready: key not available now',
      'Press Ready before counter settings',
      'Ready, machine can run',
      'Ready cancelled',
      'Machine running, panel partly locked.\nPress Ready to cancel (after current run)',
      'Run-in active, action disabled',
      'Run-in (machine idle), panel partly locked;\nPress Ready to cancel (after current run)',
      'Run-in (machine running), panel partly locked;\nPress Ready to cancel (after current run)',
      'Machine seeking home position',
      'Machine not at home position, please power cycle'
    ] }
];

/* 语言 l 的替换表：forUi = true 时 ui 表 + 首页表；按中文长度从长到短，长句先换，短词不会拆坏长句 */
const table = (l, forUi) => [...(forUi ? LANGS[l].ui : []), ...LANGS[l].map].sort((a, b) => b[0].length - a[0].length);

/* 在 Node 里翻译一段文字（提示条等不在原型页面上的文字用） */
export const trText = (l, s, forUi = true) => { for (const [a, b] of table(l, forUi)) s = s.split(a).join(b); return s; };

/* 在原型页面里执行：把 #screen 里的中文换成该语言。forUi：首页以外的页面传 true */
export const langJs = (l, forUi = false) => { const t = table(l, forUi); return !t.length ? '' : `{
  const map = ${JSON.stringify(t)};
  const w = document.createTreeWalker(document.querySelector('#screen'), NodeFilter.SHOW_TEXT);
  /* 换过的文字节点首字母大写（"电机堵转"单独出现时是 "Motor stalled"，前面带 "X " 时照常小写） */
  let n; while ((n = w.nextNode())) { let t = n.data; for (const [a, b] of map) t = t.split(a).join(b);
    if (t !== n.data) n.data = t.replace(/^(\\s*)([a-z])/, (m, s, c) => s + c.toUpperCase()); }
}`; };
