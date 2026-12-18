// Unit test the explorer's pure solver in Node. No browser, DOM or network.
const {readFileSync}=require('node:fs')
const assert=require('node:assert/strict')
const code=readFileSync('explore.html','utf8').split('<script>')[1].split('const $=id=>')[0]
const {ends,position,masks}=require('node:vm').runInNewContext(code+';({ends, position,masks})')
function bad(m) {
  const N=Array.from({length:6},()=>new Set())
  for (const [j,[a,b]] of ends.entries()) if((m>>j)&1){N[a].add(b);N[b].add(a)}
  for(let a=0;a<6;a++)for (const b of N[a])for(let c=0;c<6;c++){
    if(c===a||c===b)continue
    if(N[a].has(c)&&N[b].has(c))return true
    if(N[c].size-N[c].has(a)-N[c].has(b)>=3)return true
  }
  return false
}
let count=0
for(let m=0;m<32768;m++) {
    assert.equal(!!masks[m],bad(m))
    if(masks[m]) {
        assert.equal(m&masks[m],masks[m]);assert.ok(bad(masks[m]));count++
    }
}
assert.equal(count,28554)
for(let i=0;i<15;i++)assert.equal(position([i]).best,-2)
const line=[]
while(!position(line).over) {
  const x=position(line)
  assert.equal(x.best,line.length%2?-2:2)
  line.push(x.pick)
}
assert.equal(line.length,14)
assert.ok(position(line).witness)
console.log("PASS 32768 masks, every opener and move-14 loss",line.map(i=>ends[i].join('')).join(' '))
