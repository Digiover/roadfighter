/*
*	SDL Graphics Extension
*	Rotation routines (header)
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

#ifndef sge_rotation_H
#define sge_rotation_H

#include <SDL3/SDL.h>

/* Rotates and scales src around (px,py) and puts it at (qx,qy) in dst.
   Both surfaces must be 32 bit. The pixels are copied, not blended. */
SDL_Rect sge_transform(SDL_Surface *src, SDL_Surface *dst, float angle, float xscale, float yscale, Uint16 px, Uint16 py, Uint16 qx, Uint16 qy);

#endif /* sge_rotation_H */
