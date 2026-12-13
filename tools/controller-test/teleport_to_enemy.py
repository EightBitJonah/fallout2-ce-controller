import gdb
gdb.execute("set pagination off"); gdb.execute("set language c++")
ev=gdb.parse_and_eval
a=ev("((void*(*)(unsigned long))malloc)(8)"); m=a.cast(gdb.lookup_type("fallout::Object").pointer().pointer().pointer()); gdb.set_convenience_variable("m",m)
n=int(ev("fallout::objectListCreate(-1, fallout::gElevation, fallout::OBJ_TYPE_CRITTER, $m)"))
best=None
for i in range(n):
    o=m.dereference()[i]
    if o==ev("fallout::gDude"): continue
    gdb.set_convenience_variable("o",o)
    d=int(ev("fallout::objectGetDistanceBetween(fallout::gDude,$o)"))
    print("critter",i,"pid",hex(int(o["pid"])&0xffffffff),"tile",int(o["tile"]),"dist",d,"results",int(o["data"]["critter"]["combat"]["results"]))
    if int(o["data"]["critter"]["combat"]["results"])&0x80: continue
    if best is None or d<best[0]: best=(d,int(o["tile"]),o)
if best and gdb.convenience_variable("go"):
    t=best[1]; gdb.set_convenience_variable("t",t)
    t2=int(ev("fallout::tileGetTileInDirection($t,fallout::ROTATION_SE,5)"))
    gdb.execute("call fallout::objectSetLocation(fallout::gDude,%d,fallout::gElevation,0)"%t2)
    gdb.execute("call fallout::tileSetCenter(%d,3)"%t2)
    print("moved to",t2)
