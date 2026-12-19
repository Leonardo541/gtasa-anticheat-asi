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

#pragma once

#include "../main.h"

#define PLAYER_STATE_ONFOOT		17
#define PLAYER_STATE_PASSENGER	18
#define PLAYER_STATE_DRIVER		19

#pragma pack(push, 1)
class CRemotePlayer
{
	public:
		MEMBER_BEGIN()
			MEMBER_BEGIN()
				MEMBER_VARIABLE_OFFZERO(CPlayerPed *	m_playerped)
				MEMBER_VARIABLE(0x9,	uint8_t			m_state)
				MEMBER_VARIABLE(0xA,	uint8_t			m_seatid)
				MEMBER_VARIABLE(0xAB,	uint16_t		m_playerid)
				MEMBER_VARIABLE(0xAD,	uint16_t		m_vehicleid)
			MEMBER_END(v037)
			
			MEMBER_BEGIN()
				MEMBER_VARIABLE(0x10A,	uint8_t			m_state)
				MEMBER_VARIABLE(0x10B,	uint8_t			m_seatid)
				MEMBER_VARIABLE(0x1DD,	CPlayerPed *	m_playerped)
				MEMBER_VARIABLE(0x1E5,	uint16_t		m_playerid)
				MEMBER_VARIABLE(0x1E7,	uint16_t		m_vehicleid)
			MEMBER_END(v037_r5)
			
			MEMBER_BEGIN()
				MEMBER_VARIABLE_OFFZERO(uint16_t		m_playerid)
				MEMBER_VARIABLE(0x2,	uint16_t		m_vehicleid)
				MEMBER_VARIABLE(0x4,	CPlayerPed *	m_playerped)
				MEMBER_VARIABLE(0x1A,	uint8_t			m_state)
				MEMBER_VARIABLE(0x1B,	uint8_t			m_seatid)
			MEMBER_END(v03dl_r1)
		MEMBER_END()
	
	public:
		static void ApplyHooks();
		
		void Destructor();
		
		uint8_t GetState();
		uint8_t GetSeatId();
		CPlayerPed *GetPlayerPed();
		uint16_t GetPlayerId();
		uint16_t GetVehicleId();
};
#pragma pack(pop)
