/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : spec.h
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#ifndef _SPEC_H
#define _SPEC_H
#if 0
code unsigned char  A_COM[9] = {
	0x26,// ISO14443A_REQA				
	0x52,// ISO14443A_WUPA				
	0x93,// ISO14443A_AntiCollison_LVEL1		
	0x95,// ISO14443A_AntiCollison_LVEL2		
	0x97,// ISO14443A_AntiCollison_LVEL3		
	0x94,// ISO14443A_SELECT_LVEL1			
	0x96,// ISO14443A_SELECT_LVEL2			
	0x98,// ISO14443A_SELECT_LVEL3			
	0x50//  ISO14443A_HLTA				
};

code unsigned char  B_COM[] = {
	0x00, //ISO14443B_REQB				
	0x08, //ISO14443B_WUPB				
	0x1D, //ISO14443B_ATTRIB				
	0x50 //ISO14443B_HLTA	
};			

#else
 	unsigned char  A_COM[9] = {
	0x26,// ISO14443A_REQA				
	0x52,// ISO14443A_WUPA				
	0x93,// ISO14443A_AntiCollison_LVEL1		
	0x95,// ISO14443A_AntiCollison_LVEL2		
	0x97,// ISO14443A_AntiCollison_LVEL3		
	0x94,// ISO14443A_SELECT_LVEL1			
	0x96,// ISO14443A_SELECT_LVEL2			
	0x98,// ISO14443A_SELECT_LVEL3			
	0x50//  ISO14443A_HLTA				
};

 	unsigned char  B_COM[] = {
	0x00, //ISO14443B_REQB				
	0x08, //ISO14443B_WUPB				
	0x1D, //ISO14443B_ATTRIB				
	0x50 //ISO14443B_HLTA	
};		
#ensid

























#endif
