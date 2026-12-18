objtype=z80
</$objtype/mkfile

TARG=plat.sms
OFILES=\
	main.$O\
	bank2.$O\
	cmajor_sn.$O\

HFILES=\
	bank2.h\
	song_table.h\

$TARG:	$OFILES
	$LD -H1 -o $target $prereq

%.$O:	%.c $HFILES
	$CC $stem.c

assets/turnip.bin:	bmp/turnip.img assets/turnip_spr_pal.bin
	img2tiles -f 16x16 -p assets/turnip_spr_pal.bin bmp/turnip.img >$target

assets/map_tiles.bin assets/map_tilemap.cmraw:	tmx/map.img assets/map_pal.bin
	img2tiles -p assets/map_pal.bin -n assets/map_tilemap.cmraw -c tmx/map.img >assets/map_tiles.bin

assets/map_collision.bin:	tmx/map.map
	awk '/^layer/{f = $2 == "Collisions"; next} f{for(i = 1; i <= NF; i++) printf "%d", ($i != "-")}' tmx/map.map | tr 01 '\000\001' >$target

bank2.c bank2.h:	assets/turnip.bin assets/turnip_spr_pal.bin assets/map_tiles.bin assets/map_tilemap.cmraw assets/map_pal.bin assets/map_collision.bin
	folder2c assets bank2 2

run:V:	$TARG
	games/sms -a $TARG

clean:V:
	rm -f *.$O $TARG
