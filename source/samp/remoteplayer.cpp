/*
 * MIT License
 *
 * Copyright (c) 2026 Leonardo541
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#include "../main.h"

MEMBER_TYPEDEF(CRemotePlayer, int, Destructor_t);

static Destructor_t pfnDestructor = NULL;

void CRemotePlayer::ApplyHooks()
{
	if(samp_version == SAMP_VERSION_037)
	{
		MEMBER_CALL(samp_address + 0x00010A7E, CRemotePlayer, Destructor);
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		MEMBER_CALL(samp_address + 0x00013F8E, CRemotePlayer, Destructor);
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		MEMBER_CALL(samp_address + 0x00013E3E, CRemotePlayer, Destructor);
	}
}

void CRemotePlayer::Destructor()
{
	int max_rows = config.GetPtr()->GetJackedMaxRows();
	
	if(max_rows > 0)
	{
		uint16_t playerid = GetPlayerId();
		
		for(std::vector<CRefPtr<CJacked>>::iterator it = jacked_list.begin(); it != jacked_list.end(); it++)
		{
			CRefPtr<CJacked> jacked = *it;
			
			if(jacked.GetPtr()->GetPlayerId() == playerid && !jacked.GetPtr()->GetPlayerDisconnected())
			{
				jacked.GetPtr()->SetPlayerDisconnected(true);
			}
			
			if(jacked.GetPtr()->GetDriverId() == playerid && !jacked.GetPtr()->GetDriverDisconnected())
			{
				jacked.GetPtr()->SetDriverDisconnected(true);
			}
		}
	}
	
	METHOD_CALL(this, pfnDestructor);
}

uint8_t CRemotePlayer::GetState()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return v037.m_state;
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return v037_r5.m_state;
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return v03dl_r1.m_state;
	}
	
	return 0xFF;
}

uint8_t CRemotePlayer::GetSeatId()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return v037.m_seatid;
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return v037_r5.m_seatid;
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return v03dl_r1.m_seatid;
	}
	
	return 0xFF;
}

CPlayerPed *CRemotePlayer::GetPlayerPed()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return v037.m_playerped;
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return v037_r5.m_playerped;
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return v03dl_r1.m_playerped;
	}
	
	return NULL;
}

uint16_t CRemotePlayer::GetPlayerId()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return v037.m_playerid;
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return v037_r5.m_playerid;
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return v03dl_r1.m_playerid;
	}
	
	return 0xFFFF;
}

uint16_t CRemotePlayer::GetVehicleId()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return v037.m_vehicleid;
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return v037_r5.m_vehicleid;
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return v03dl_r1.m_vehicleid;
	}
	
	return 0xFFFF;
}
