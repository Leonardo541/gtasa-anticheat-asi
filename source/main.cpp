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

#include "main.h"

uint32_t samp_address = 0;
uint32_t samp_version = 0;

CRefPtr<CConfig> config;

std::vector<CRefPtr<CJacked>> jacked_list;

POINTS mouse_position = {0, 0};

POINT text_size_pname = {0, 0};
POINT text_size_4chrs = {0, 0};
POINT text_size_2chrs = {0, 0};

POINT text_size_previously_alerted = {0, 0};
POINT text_size_teleport_exploit = {0, 0};
POINT text_size_flipping_exploit = {0, 0};
POINT text_size_explosion_exploit = {0, 0};
POINT text_size_from_another_vehicle = {0, 0};

bool calc_text_size = true;

typedef int (__cdecl *EndLoop_t)(void *camera);

EndLoop_t pfnEndLoop = NULL;

bool Unlock(uint32_t address, int len)
{
	DWORD oldp;
	return !!VirtualProtect((void *)address, len, PAGE_EXECUTE_READWRITE, &oldp);
}

void Call(uint32_t address, uint32_t function, uint32_t *old)
{
	if(Unlock(address, 5))
	{
		if(*(uint8_t *)(address) == 0xE8)
		{
			if(old != NULL)
				*old = *(uint32_t *)(address + 1) + (address + 5);
			
			*(uint32_t *)(address + 1) = function - (address + 5);
		}
	}
}

void Initialize()
{
	BitStream::ApplyHooks();
	CCmdWindow::ApplyHooks();
	CConfigFile::ApplyHooks();
	CFontRender::ApplyHooks();
	CNetGame::ApplyHooks();
	CRemotePlayer::ApplyHooks();
	
	config = new CConfig();
	
	if(config.GetPtr()->GetJackedExamples())
	{
		CRefPtr<CJacked> jacked1 = new CJacked(0, "Teleport_Example", 1, "Driver_Name", 500.0f, 1.0f, 1250.0f, 0.0f, vector_t(), 0.0f, 0.0f, 1, time(NULL), true, JACKED_REASON_TELEPORT_EXPLOIT);
		jacked1.GetPtr()->SetPlayerDisconnected(true);
		jacked1.GetPtr()->SetDriverDisconnected(true);
		jacked_list.push_back(jacked1);
		
		CRefPtr<CJacked> jacked2 = new CJacked(0, "Flipping_Example", 1, "Driver_Name", 0.0f, -1.0f, 1250.0f, 0.0f, vector_t(), 0.0f, 0.0f, 1, time(NULL), true, JACKED_REASON_FLIPPING_EXPLOIT);
		jacked2.GetPtr()->SetPlayerDisconnected(true);
		jacked2.GetPtr()->SetDriverDisconnected(true);
		jacked_list.push_back(jacked2);
		
		CRefPtr<CJacked> jacked3 = new CJacked(0, "Explosion_Example", 1, "Driver_Name", 0.0f, 1.0f, 100.0f, -1150.0f, vector_t(), 0.0f, 0.0f, 1, time(NULL), true, JACKED_REASON_EXPLOSION_EXPLOIT);
		jacked3.GetPtr()->SetPlayerDisconnected(true);
		jacked3.GetPtr()->SetDriverDisconnected(true);
		jacked_list.push_back(jacked3);
	}
}

uint32_t CheckVersion()
{
	FILE *file = fopen("samp.dll", "rb");
	
	if(file != NULL)
	{
		uint32_t crc = crc32_file(file);
		
		fclose(file);
		
		if(crc == 0x831D3AE6)
			return SAMP_VERSION_037;
		
		if(crc == 0xCA3DAB05)
			return SAMP_VERSION_037_R5;
		
		if(crc == 0x155B1F75)
			return SAMP_VERSION_03DL_R1;
	}
	
	return 0;
}

CConfigFile *GetConfigFile()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return *(CConfigFile **)(samp_address + 0x0021A0E0);
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return *(CConfigFile **)(samp_address + 0x0026EB7C);
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return *(CConfigFile **)(samp_address + 0x002ACA0C);
	}
	
	return NULL;
}

CFontRender *GetFontRender()
{
	if(samp_version == SAMP_VERSION_037)
	{
		return *(CFontRender **)(samp_address + 0x0021A0FC);
	}
	else if(samp_version == SAMP_VERSION_037_R5)
	{
		return *(CFontRender **)(samp_address + 0x0026EB9C);
	}
	else if(samp_version == SAMP_VERSION_03DL_R1)
	{
		return *(CFontRender **)(samp_address + 0x002ACA2C);
	}
	
	return NULL;
}

int EndLoop(void *camera)
{
	int ret = pfnEndLoop(camera);
	
	if(*(uint32_t *)0x00C8D4C0 == 9)
	{
		static bool initialized = false;
		
		if(!initialized)
		{
			if(samp_address == 0)
				samp_address = (uint32_t)GetModuleHandle("samp.dll");
			
			if(samp_address != 0)
			{
				if(samp_version == 0)
					samp_version = CheckVersion();
				
				if(samp_version != 0)
				{
					CConfigFile *configfile = GetConfigFile();
					
					if(configfile != NULL)
					{
						Initialize();
						initialized = true;
					}
				}
				else
				{
					// unsupported version
					initialized = true;
				}
			}
		}
	}
	
	return ret;
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved)
{
	if(reason == DLL_PROCESS_ATTACH)
	{
		Call(0x0053EC01, (uint32_t)EndLoop, (uint32_t *)&pfnEndLoop);
	}
	else if(reason == DLL_PROCESS_DETACH)
	{
		
	}
	
	return TRUE;
}
