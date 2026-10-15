// 从 ICL 里取出指定 ID 的图（还原成普通 JPG）：node icl_extract.js <icl> <id,...> <输出目录>
const fs = require('fs'), path = require('path');
const [icl, ids, dir] = process.argv.slice(2);
const b = fs.readFileSync(icl); fs.mkdirSync(dir, { recursive: true });
for (const id of ids.split(',').map(Number)) {
  const o = b.readUInt32BE(0x10 + 4 * id); if (!o) { console.log(id, '无'); continue; }
  let j = b.slice(o + 10); j = Buffer.from(j.slice(0, j.indexOf(Buffer.from([0xff, 0xd9])) + 2));
  let p = 2; for (;;) { const m = j[p + 1], n = j.readUInt16BE(p + 2); if (m === 0xda) { if (n === 15) j = Buffer.concat([j.slice(0, p + 2), Buffer.from([0, 12]), j.slice(p + 4, p + 14), j.slice(p + 17)]); break; } p += 2 + n; }
  fs.writeFileSync(path.join(dir, id + '.jpg'), j); console.log(id, b.readUInt16BE(o) + 'x' + b.readUInt16BE(o + 2), j.length, 'B');
}
