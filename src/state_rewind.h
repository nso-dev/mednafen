/******************************************************************************/
/* Mednafen - Multi-system Emulator                                           */
/******************************************************************************/
/* state_rewind.h:
**  Copyright (C) 2014-2016 Mednafen Team
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software Foundation, Inc.,
** 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
*/

#ifndef __MDFN_STATE_REWIND_H
#define __MDFN_STATE_REWIND_H

namespace Mednafen
{
bool MDFNSRW_IsRunning(void) noexcept;
bool MDFNSRW_LastRewound(void) noexcept;	// NSO
#ifdef NSO_RUNAHEAD	// NSO_RUNAHEAD (off; build with -DNSO_RUNAHEAD): run-ahead previews of the frames around the paused one, shelved for now (ac71034)
// NSO: a copy of the recorded state `depth` frames before the latest one (0 = the latest), without
// changing the rewind history; nullptr if it is not there.
class MemoryStream;
MemoryStream* MDFNSRW_NsoPeek(unsigned depth) noexcept;
#endif
void MDFNSRW_Begin(void) noexcept;
void MDFNSRW_End(void) noexcept;
bool MDFNSRW_Frame(bool) noexcept;
}

#endif
