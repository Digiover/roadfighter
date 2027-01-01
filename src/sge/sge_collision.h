/*
*	SDL Graphics Extension
*	Collision routines (header)
*
*	Started 000625
*
*	License: LGPL v2+ (see the file LICENSE)
*	(c)1999-2003 Anders Lindström
*/

/*********************************************************************
 *  This library is free software; you can redistribute it and/or    *
 *  modify it under the terms of the GNU Library General Public      *
 *  License as published by the Free Software Foundation; either     *
 *  version 2 of the License, or (at your option) any later version. *
 *********************************************************************/

/*
*	Reduced for Road Fighter Remake and ported to SDL3: only the parts that
*	the game uses are left.
*/

#ifndef sge_collision_H
#define sge_collision_H

#include <SDL3/SDL.h>

/* The collision struct */
typedef struct
{
	Uint8 *map;
	Uint16 w,h;
} sge_cdata;

sge_cdata *sge_make_cmap(SDL_Surface *img);
int sge_cmcheck(sge_cdata *cd1,Sint16 x1,Sint16 y1, sge_cdata *cd2,Sint16 x2,Sint16 y2);
Sint16 sge_get_cx(void);
Sint16 sge_get_cy(void);
void sge_destroy_cmap(sge_cdata *cd);

#endif /* sge_collision_H */
