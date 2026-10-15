/*
 * check_overlap.mjs —— 检查 DGUS 布局里有没有互相压的控件：node check_overlap.mjs（先跑 home_dgus.mjs 生成 work/layout.json）
 *
 * 检查两类：
 *   1. 同一页上两个按键的触控区有重叠（DGUS 里看到"按钮交叉"，按到重叠处不确定触发哪一个）
 *   2. 同一图标区域的相邻两个图标互相压（例如列表各行用同一尺寸的图，行高是小数时会压到下一行 1 像素）
 * 字段的逐字格子（名字带 _序号）是故意按半个字宽错开排的，不算。提示条盖在最上面，也不算。
 * 有问题时列出页号和控件名，退出码 1。
 */
import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';

const HERE = dirname(fileURLToPath(import.meta.url));
const L = JSON.parse(readFileSync(join(HERE, 'work', 'layout.json'), 'utf8'));
const bad = [];

for (const pg of L.pages) {
  /* 1. 按键触控区（x1,y1,x2,y2 都含边界） */
  const keys = pg.controls.filter(c => c.type === 'key');
  for (let i = 0; i < keys.length; i++)
    for (let j = i + 1; j < keys.length; j++) {
      const a = keys[i], b = keys[j];
      if (a.x1 <= b.x2 && b.x1 <= a.x2 && a.y1 <= b.y2 && b.y1 <= a.y2)
        bad.push(`页 ${pg.id} 触控区重叠：${a.name} [${a.x1},${a.y1},${a.x2},${a.y2}] × ${b.name} [${b.x1},${b.y1},${b.x2},${b.y2}]`);
    }
  /* 2. 同一区域的图标（按名字去掉结尾序号分组） */
  const groups = {};
  for (const c of pg.controls.filter(c => c.type === 'icon' && !/^toast\./.test(c.name)))
    (groups[c.name.replace(/\d+(_\d+)?$/, '')] ||= []).push(c);
  for (const list of Object.values(groups)) {
    if (/_\d+$/.test(list[0].name)) continue;          /* 字段的逐字格子 */
    for (let i = 0; i < list.length; i++)
      for (let j = i + 1; j < list.length; j++) {
        const a = list[i], b = list[j];
        if (a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h)
          bad.push(`页 ${pg.id} 图标互压：${a.name} [${a.x},${a.y},${a.w}×${a.h}] × ${b.name} [${b.x},${b.y},${b.w}×${b.h}]`);
      }
  }
}
if (bad.length) { bad.forEach(x => console.log(x)); console.log(`共 ${bad.length} 处`); process.exit(1); }
console.log(`全部 ${L.pages.length} 页：触控区、同区域图标都没有互相压`);
