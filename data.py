import zipfile,csv,io,json,glob
a=[]
for f in sorted(glob.glob('../2025*.zip')):
 z=zipfile.ZipFile(f)
 for r in csv.reader(io.TextIOWrapper(z.open(z.namelist()[0]))):
  a.append([int(r[0])//1000,*map(float,r[1:6])])
assert len(a)==35040 and all(y[0]-x[0]==900000 for x,y in zip(a,a[1:]))
json.dump(a,open('bars.json','w'))
