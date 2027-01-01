/*  Copyright 2003-2009 Santi Ontanon <santi.ontanon@terra.es>
    Work continued by 2017 Carlos Donizete Froes [a.k.a coringao]

    This file is part of Road Fighter Remake.

    Road Fighter Remake is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    Road Fighter Remake is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Road Fighter Remake; if not, write to the Free Software
    Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301  USA
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "sound.h"

#include "CTile.h"
#include "CObject.h"
#include "CGame.h"
#include "CRoadFighter.h"
#include "filehandling.h"

/* First line of the configuration file. Files without it are from version 1.1.0
   or older: these have SDL 1.2 key numbers, that mean other keys in SDL2. */ 
#define CONFIGURATION_HEADER	"SCANCODES"


void CRoadFighter::load_configuration(void)
{
	char header[16];
	int keys[6],extras,i;
	bool ok;
	FILE *fp;

	fp=f1open("RoadFighter.cfg", "r", USERDATA);
	ok=(fp!=0 &&
		1==fscanf(fp,"%15s",header) &&
		strcmp(header,CONFIGURATION_HEADER)==0);
	for(i=0;ok && i<6;i++) {
		ok=(1==fscanf(fp,"%i",&keys[i]) &&
			keys[i]>0 && keys[i]<SDL_SCANCODE_COUNT);
	} /* for */ 
	if (ok) ok=(1==fscanf(fp,"%i",&extras));
	if (fp!=0) fclose(fp);

	if (!ok) {
		default_configuration();
		save_configuration();
		return;
	} /* if */ 

	left_key=keys[0];
	right_key=keys[1];
	fire_key=keys[2];
	left2_key=keys[3];
	right2_key=keys[4];
	fire2_key=keys[5];
	game_remake_extras=(extras==1);

} /* CRoadFighter::load_configuration */ 


void CRoadFighter::save_configuration(void)
{
	FILE *fp;

	fp=f1open("RoadFighter.cfg", "w", USERDATA);
	if (fp==0) return;
	fprintf(fp,"%s\n",CONFIGURATION_HEADER);
	fprintf(fp,"%i %i %i\n",left_key,right_key,fire_key);
	fprintf(fp,"%i %i %i\n",left2_key,right2_key,fire2_key);
	if (game_remake_extras) fprintf(fp,"1\n");
					   else fprintf(fp,"0\n");
	fclose(fp);
} /* CRoadFighter::save_configuration */ 


void CRoadFighter::default_configuration(void)
{
	left_key=SDL_SCANCODE_LEFT;
	right_key=SDL_SCANCODE_RIGHT;
	fire_key=SDL_SCANCODE_SPACE;

	left2_key=SDL_SCANCODE_A;
	right2_key=SDL_SCANCODE_D;
	fire2_key=SDL_SCANCODE_LSHIFT;

	game_remake_extras=true;
} /* CRoadFighter::default_configuration */ 

