/*  This file is part of Road Fighter Remake.

    Road Fighter Remake is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.
*/

#ifndef __ROADFIGHTER_ARGUMENTS
#define __ROADFIGHTER_ARGUMENTS

#define MAX_SLOW_FUEL	10
#define MAX_EXTRA_FUEL	4

extern int start_level;

/* Cheats, 1 = normal game: */
extern int slow_fuel;	/* Fuel drains this many times slower */
extern int extra_fuel;	/* This many times the normal number of fuel charges */

/* Usage: roadfighter [level] [--slow-fuel[=N]] [--extra-fuel[=N]] */
void parse_arguments(int argc,char **argv);

#endif
