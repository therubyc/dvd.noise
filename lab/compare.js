const fs=require('fs'),a=fs.readFileSync('air0.raw'),b=fs.readFileSync('air1.raw'),ab=Buffer.alloc(a.length),solo=Buffer.alloc(a.length);
for(let i=0;i<a.length/4;i++){let t=i/88200,v=a.readFloatLE(i*4),delta=b.readFloatLE(i*4)-v;solo.writeFloatLE(delta*2.7,i*4);ab.writeFloatLE(v+delta*Math.max(0,Math.min(1,((t%16)-7.98)*25,(16-t%16)*25)),4*i)}
fs.writeFileSync('air5.raw',solo);fs.writeFileSync('air6.raw',ab)
