/*
  This Source Code Form is subject to the terms of the Mozilla Public
  License, v. 2.0. If a copy of the MPL was not distributed with this
  file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include "stadio.h"

#include "psx/archive.h"
#include "psx/mem.h"

//Stage background structure
typedef struct
{
	//Stage background base structure
	StageBack back;
	
	//Textures
	Gfx_Tex tex_back0; //Stadium, left half
	Gfx_Tex tex_back1; //Stadium, right half
} Back_Stadio;

//Stage functions
void Back_Stadio_DrawBG(StageBack *back)
{
	Back_Stadio *this = (Back_Stadio*)back;
	
	//Slow parallax so the stadium feels far away
	fixed_t fx = FIXED_MUL(stage.camera.x, FIXED_DEC(6,10));
	fixed_t fy = FIXED_MUL(stage.camera.y, FIXED_DEC(6,10));
	
	//Each half is 255x255 in the texture, drawn at 330x330
	RECT left_src  = {0, 0, 255, 255};
	RECT right_src = {0, 0, 255, 255};
	
	RECT_FIXED left_dst = {
		FIXED_DEC(-330,1) - fx,
		FIXED_DEC(-190,1) - fy,
		FIXED_DEC(330,1),
		FIXED_DEC(330,1)
	};
	RECT_FIXED right_dst = {
		FIXED_DEC(0,1) - fx,
		FIXED_DEC(-190,1) - fy,
		FIXED_DEC(330,1),
		FIXED_DEC(330,1)
	};
	
	Stage_DrawTex(&this->tex_back0, &left_src, &left_dst, stage.camera.bzoom);
	Stage_DrawTex(&this->tex_back1, &right_src, &right_dst, stage.camera.bzoom);
}

void Back_Stadio_Free(StageBack *back)
{
	Back_Stadio *this = (Back_Stadio*)back;
	
	//Free structure
	Mem_Free(this);
}

StageBack *Back_Stadio_New(void)
{
	//Allocate background structure
	Back_Stadio *this = (Back_Stadio*)Mem_Alloc(sizeof(Back_Stadio));
	if (this == NULL)
		return NULL;
	
	//Set background functions
	this->back.tick = NULL;
	this->back.draw_fg = NULL;
	this->back.draw_md = NULL;
	this->back.draw_bg = Back_Stadio_DrawBG;
	this->back.free = Back_Stadio_Free;
	
	//Load background textures
	IO_Data arc_back = IO_Read("\\WEEK2\\BACK.ARC;1");
	Gfx_LoadTex(&this->tex_back0, Archive_Find(arc_back, "back0.tim"), 0);
	Gfx_LoadTex(&this->tex_back1, Archive_Find(arc_back, "back1.tim"), 0);
	Mem_Free(arc_back);
	
	return (StageBack*)this;
}
