/*  This file is part of Road Fighter Remake.

    Road Fighter Remake is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.
*/

#include <stdio.h>
#include <string.h>

#include "arguments.h"

int start_level=1;
int slow_fuel=1;
int extra_fuel=1;


/* Handles "name" (value 2) and "name=N" (N limited to 1 - max).
   Returns false if 'arg' is another option or N is not a number. */
static bool parse_factor(const char *arg,const char *name,int max,int *value)
{
	size_t len=strlen(name);
	int n=2;
	char rest;

	if (strncmp(arg,name,len)!=0) return false;
	if (arg[len]!=0) {
		if (arg[len]!='=' || 1!=sscanf(arg+len+1,"%d%c",&n,&rest)) return false;
	} /* if */

	if (n<1) n=1;
	if (n>max) n=max;
	*value=n;
	return true;
} /* parse_factor */


void parse_arguments(int argc,char **argv)
{
	int i,tmp;

	for(i=1;i<argc;i++) {
		if (parse_factor(argv[i],"--slow-fuel",MAX_SLOW_FUEL,&slow_fuel)) continue;
		if (parse_factor(argv[i],"--extra-fuel",MAX_EXTRA_FUEL,&extra_fuel)) continue;
		if (1==sscanf(argv[i],"%i",&tmp)) {
			start_level=tmp;
			if (start_level<1 || start_level>6) start_level=1;
			continue;
		} /* if */
		fprintf(stderr,"Ignoring unknown argument: %s\n",argv[i]);
	} /* for */
} /* parse_arguments */
