import subprocess as sp,zipfile,os
with zipfile.ZipFile("dvd.noise-Air-WAV.zip","w") as z:
 for i,name in enumerate(['Dry','With-Air','Undertow','Murmur','Oxide','Air-Solo','AB']):
  n='dvd.noise-'+name
  args=['ffmpeg','-loglevel','error','-y','-f','f32le','-ar','44100','-ac','2','-i','air%d.raw'%i,'-c:a','pcm_s24le',n+'.wav']
  if i in (1,5,6):args+=['-b:a','256k',n+'.mp3']
  sp.run(args,check=True)
  z.write(n+'.wav')
  print(n,os.stat(n+'.wav').st_size)
with zipfile.ZipFile("dvd.noise-Air-WAV.zip") as z:print(z.testzip())
