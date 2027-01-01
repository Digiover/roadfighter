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

#ifndef __BRAIN_SDL_SOUND
#define __BRAIN_SDL_SOUND

#include <SDL3_mixer/SDL_mixer.h>

#define SOUND_MAX_VOLUME	128

typedef MIX_Audio * SOUNDT;

bool Sound_initialization(void);
void Sound_release(void);

/* The functions that play a sound return its channel, or -1: */ 
SOUNDT Sound_create_sound(const char *file);
void Sound_delete_sound(SOUNDT s);
int Sound_play(SOUNDT s);
/* Plays a sound faster and higher (pitch>1) or slower and lower (pitch<1), 
   on the given channel or, with channel -1, on a free one: */ 
int Sound_play_pitched(SOUNDT s,int channel,float pitch,float left,float right);
void Sound_stop(int channel);

/* Times: 0 plays the music once, -1 repeats it forever. */ 
void Sound_create_music(const char *f1,int times);
void Sound_release_music(void);
void Sound_music_volume(int volume);

#endif
