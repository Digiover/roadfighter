Road Fighter Remake for GNU/Linux
=================================

This game was developed for the **RETRO-REMAKES REMAKE COMPETITION**
organized by http://www.remakes.org hoping to win a prize!

We hope that you can enjoy playing it as much as we have enjoyed developing it!!

If you want to know more about this game, you can visit:

http://www.braingames.getput.com

After the competition deadline, you will be able to find more information about
the game there.

Disclaimer:
-----------

This is the unofficial remake of Konami **ROAD FIGHTER** which was originally
released in 1985 for the MSX home computer systems.

Making sure that Konami won't sue us, we are telling you that we are not related
to Konami in any way except for liking their excellent games.

Also, this is a not-for-profit remake. So, we don't get any money from remaking
this or any other Konami titles.

Credits:
--------

> Programming: Santi Ontañón
>
> Graphics: Miikka Poikela
>
> Music/SFX: Jorrith Schaap
>
> Beta Testing: Jason Eames, Miikka Poikela, Jorrith Schaap, Santi Ontañón

Special Thanks To:
------------------

 * The Retro Remakes crew, for organizing this wonderful competition!
 * Konami, for releasing the original game!
 * Lars the 18TH, for the gamemap picture
 * Manuel Bilderbeek, for the Linux port

**Necessary dependencies**
--------------------------

You will need to have the following dependencies installed:

**SDL3, SDL3_image, SDL3_mixer, SDL3_ttf, fonts-dejavu**

On Debian/Ubuntu you can get the packages, except SDL3_mixer, by typing:

    # apt install g++ make pkg-config libsdl3-dev libsdl3-image-dev libsdl3-ttf-dev fonts-dejavu

SDL3_mixer is not in the packages of Ubuntu 26.04. Install `libsdl3-mixer-dev` if your
distribution has it, or build SDL3_mixer 3.2 from https://github.com/libsdl-org/SDL_mixer

The game first looks for the DejaVu fonts in `/usr/share/fonts/truetype/dejavu` and
then in its own `fonts` directory, so it also works without the font package.

Compilation:
------------

To build game, do from the source directory:

    $ make clean && make

Once the compilation has finished, execute the created binary:

    $ ./roadfighter

On Windows, extract these SDL3 "VC" development packages from https://github.com/libsdl-org
to `..\sdl3`, each in a folder with the name of its zip file, and run `build-windows.cmd`
(needs the Visual Studio C++ tools). The game ends up in `build\windows`.

 * SDL3-devel-3.4.22-VC.zip
 * SDL3_image-devel-3.4.10-VC.zip
 * SDL3_mixer-devel-3.2.6-VC.zip
 * SDL3_ttf-devel-3.2.2-VC.zip

Command-line options:
---------------------

    $ ./roadfighter [level] [--slow-fuel[=N]] [--extra-fuel[=N]]

 * `level`: start at this level (1 to 6)
 * `--slow-fuel[=N]`: cheat, fuel drains N times slower (1 to 10, default 2)
 * `--extra-fuel[=N]`: cheat, N times as many fuel charges on the road (1 to 4, default 2)

See [CHEATS.md](CHEATS.md) for what the cheats do exactly.

License
=======

> The Road Fighter Remake project as a whole is distributed under the terms of
> the GNU General Public License, version 2 or later, since it contains code
> made available under multiple GPL-compatible licenses.
> We would encourage new contributors to distribute files under this license.

* Copyright (c) 2003-2009 **Santi Ontanon** (Brain Games) - This file was
officially downloaded from http://roadfighter.jorito.net
* Copyright (c) 2017-2019 Work continued by **Carlos Donizete Froes [a.k.a coringao]**
