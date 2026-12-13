import array,math
a=array.array('f',open('abc.f32','rb').read());b=array.array('f',open('keys.f32','rb').read())
for k in range(3):
 x=[(v-.58*d)/.42 for v,d in zip(a[k*len(b):],b)]
 print(max(map(abs,x)),math.sqrt(sum(t*t for t in x)/sum(t*t for t in b)))
