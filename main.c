#include <u.h>
#include <sms.h>
#include <banjo.h>

#include "bank2.h"
#include "song_table.h"

#define DIR_LEFT 0
#define DIR_RIGHT 1

char map[12*64] = {
	8,5,9,0,0,0,0,0,0,0,0,0,3,5,5,4,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,10,0,0,0,0,0,0,0,0,8,5,5,9,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,8,9,0,0,0,0,0,2,0,2,0,2,0,0,2,0,2,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,2,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,3,10,4,0,0,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,10,10,10,0,0,0,0,0,0,0,0,2,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,4,0,0,0,0,0,0,0,0,8,10,9,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,10,0,0,0,0,0,0,0,10,0,5,5,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,3,5,5,4,0,0,0,0,0,0,0,3,5,5,5,4,10,0,0,0,0,2,2,2,2,0,0,2,0,2,0,2,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,3,5,5,5,5,4,0,0,0,0,0,3,5,5,5,5,5,4,0,0,0,2,2,0,0,2,2,0,2,0,2,0,0,0,0,2,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	1,1,1,1,1,1,1,1,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,7,7,1,1,1,1,1,1,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	6,6,6,6,6,6,6,6,0,0,0,10,3,6,6,6,6,6,6,6,6,6,6,6,6,7,7,6,6,6,6,6,6,7,7,7,7,7,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	6,6,6,6,6,6,6,6,7,7,7,7,7,6,6,6,6,6,6,6,6,6,6,6,6,7,7,6,6,6,6,6,6,7,7,7,7,7,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

struct player {
	int x;
	int y;
	int cam, oldcam;
	int xspeed;
	int yspeed;
	unsigned char direction;
	unsigned char frame;
	unsigned char frame_t;
};

char running[4] = {0, 1, 2, 1};

int camera(int x) {
	x -= 128;
	if (x < 0) return 0;
	if (x > 64*16 - 256) return 64*16 - 256;
	return x;
}

char map_get(int x, int y) {
	char t = map[((y>>4)<<6)+(x>>4)];
	return t == 1 || t == 6 || t == 2;
}

void update_player(struct player *p) {
	unsigned int keys = SMS_getKeysStatus();
	unsigned int keys_pressed = SMS_getKeysPressed();

	if (keys & PORT_A_KEY_LEFT) {
		p->xspeed -= 4;
		if (p->xspeed < -32) p->xspeed = -32;
		p->direction = DIR_LEFT;
	} else if (keys & PORT_A_KEY_RIGHT) {
		p->xspeed += 4;
		if (p->xspeed > 32) p->xspeed = 32;
		p->direction = DIR_RIGHT;
	} else {
		if (p->xspeed > 0) p->xspeed -= 4;
		if (p->xspeed < 0) p->xspeed += 4;
		p->frame_t = 0;
	}

	if (keys_pressed & PORT_A_KEY_1 && p->yspeed == 0)
		p->yspeed = -64;
	else
		p->yspeed += 3;

	if (p->yspeed < 0 && (map_get(p->x, p->y-1) || map_get(p->x+15, p->y-1))) {
		p->yspeed = 0;
		p->y = (p->y + 15)>>4<<4;
	} else if (p->yspeed > 0 && (map_get(p->x, p->y+16) || map_get(p->x+15, p->y+16))) {
		p->yspeed = 0;
		p->y = p->y>>4<<4;
	}

	if (p->xspeed < 0 && (map_get(p->x-1, p->y) || map_get(p->x-1, p->y+15))) {
		p->xspeed = 0;
		p->x = (p->x + 15)>>4<<4;
	} else if (p->xspeed > 0 && (map_get(p->x+16, p->y) || map_get(p->x+16, p->y+15))) {
		p->xspeed = 0;
		p->x = p->x>>4<<4;
	}

	p->x += p->xspeed>>4;
	p->y += p->yspeed>>4;

	if (p->x < 8) p->x = 8;
	else if (p->x > 256*4-16) p->x = 256*4-16;
	if (p->y > 192) p->y = 0;

	if (p->yspeed != 0) {
		p->frame = 0;
	} else if (p->xspeed != 0) {
		p->frame_t = (p->frame_t + 1) % 16;
		p->frame = running[p->frame_t>>2];
	} else {
		p->frame = 3;
	}

	p->oldcam = p->cam;
	p->cam = camera(p->x);
}

void scroll(struct player *p) {
	int cam = p->cam, old = p->oldcam;
	int c = (cam + 255) >> 3;
	if (c > (old + 255) >> 3)
		SMS_loadTileMapColumn(c & 31, 0, &map_tilemap_cmraw[c * 48], 24);
	c = (cam + 8) >> 3;
	if (c < (old + 8) >> 3)
		SMS_loadTileMapColumn(c & 31, 0, &map_tilemap_cmraw[c * 48], 24);
	SMS_setBGScrollX(-cam);
}

void draw_player(struct player *p) {
	int x = p->x - p->cam;
	SMS_addTwoAdjoiningSprites(x, p->y  , 0 + p->direction*16 + p->frame*4);
	SMS_addTwoAdjoiningSprites(x, p->y+8, 2 + p->direction*16 + p->frame*4);
}

void load_flipped_tiles(const unsigned char *src, unsigned int tile, unsigned char n) {
	unsigned char buf[32];
	for (unsigned char t = 0; t < n; t++) {
		for (unsigned char i = 0; i < 32; i++) {
			unsigned char b = src[((t ^ 1) << 5) + i], r = 0;
			for (unsigned char k = 0; k < 8; k++) {
				r = r << 1 | (b & 1);
				b >>= 1;
			}
			buf[i] = r;
		}
		SMS_loadTiles(buf, tile + t, 32);
	}
}

void main(void)
{
	SMS_VRAMmemsetW(0, 0x0000, 16384);

	SMS_VDPturnOnFeature(VDPFEATURE_HIDEFIRSTCOL);

	banjo_init(MODE_SN);
	banjo_set_song_table(song_table_sn);

	SMS_loadTiles(turnip_bin, 256, turnip_bin_size);
	load_flipped_tiles(turnip_bin, 256+16, 16);
	SMS_loadSpritePalette(turnip_spr_pal_bin);

	SMS_loadTiles(map_tiles_bin, 0, map_tiles_bin_size);
	SMS_loadBGPalette(map_pal_bin);
	SMS_setBackdropColor(1);

	for (int x = 0; x < 32; x++)
		SMS_loadTileMapColumn(x, 0, &map_tilemap_cmraw[x*48], 24);

	SMS_displayOn();

	struct player p;
	p.x = 8;
	p.cam = 0;
	p.oldcam = 0;
	p.y = 16;
	p.direction = DIR_RIGHT;
	p.frame = 0;
	p.yspeed = 0;
	p.xspeed = 0;

	banjo_queue_song(0);

	for(;;) {
		update_player(&p);

		SMS_initSprites();
		draw_player(&p);

		SMS_waitForVBlank();
		scroll(&p);
		SMS_copySpritestoSAT();

		banjo_update();
	}
}

SMS_EMBED_SEGA_ROM_HEADER(9999, 0);
SMS_EMBED_SDSC_HEADER_AUTO_DATE(1, 0, "kivutar", "platformer", "A platformer example");
