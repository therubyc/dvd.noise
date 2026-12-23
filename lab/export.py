import subprocess as sp,glob,zipfile
with zipfile.ZipFile("dvd.noise-01-WAV.zip","w") as z:
 for f in sorted(glob.glob('*.raw')):
  n='dvd.noise-'+f[:-4]
  sp.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ar','44100','-ac','2','-i',f,'-c:a','pcm_s24le',n+'.wav','-b:a','256k',n+'.mp3'],check=True)
  z.write(n+'.wav')
