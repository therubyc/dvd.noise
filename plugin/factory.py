import ctypes as c,pathlib
p=next(pathlib.Path("build/Noise_artefacts").rglob("x86_64-win/*.vst3"))
m=c.WinDLL(str(p.absolute()))
assert m.InitDll()
m.GetPluginFactory.restype=c.c_void_p
f=m.GetPluginFactory()
assert f
v=c.cast(f,c.POINTER(c.POINTER(c.c_void_p)))[0]
count=c.WINFUNCTYPE(c.c_int,c.c_void_p)(v[4])(f)
print("VST3 classes",count)
assert count>=2
for i in range(2):
 info=c.create_string_buffer(116)
 assert c.WINFUNCTYPE(c.c_int,c.c_void_p,c.c_int,c.c_void_p)(v[5])(f,i,info)==0
 print(info.raw[20:52].split(b'\0')[0],info.raw[52:].split(b'\0')[0])
c.WINFUNCTYPE(c.c_int,c.c_void_p)(v[2])(f)
assert m.ExitDll()
