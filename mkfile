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

run:V:	$TARG
	games/sms -a $TARG

clean:V:
	rm -f *.$O $TARG
