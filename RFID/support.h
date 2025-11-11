/*
********************************************************************************
* 3ALogics Inc.
* 7th Floor, Hyundai-office Bldg., 9-4, Sunae-dong. Bundang-gu, Seongnam-si,
* Gyeonggi-do, 463-783, Korea
*
* (c) Copyright 2007, 3ALogics, Korea
*
* Hardware : RSK-300
* Filename : common.h
* Version  : 1.0
* Programmer(s): Suk-Byoung Chea
* Created : 2007/12/10
* Description : 
********************************************************************************
*/
#ifndef _SUPPORT_H
#define _SUPPORT_H


//------------------------------------------------------------------------------
//Protocol define
//------------------------------------------------------------------------------
#define PRO_ETC						0xCC
#define PRO_ISO14443A				0x01
#define PRO_ISO14443B				0x02
#define PRO_ISO15693				0x03
#define PRO_TAGIT					0x04

//------------------------------------------------------------------------------
//Tag Response define
//------------------------------------------------------------------------------
#define RESPONSE_OK					0x01
#define RESPONSE_FAIL					0x00
#define UID_NOT						0x09
#define SPEC_NOT					0xFF


//------------------------------------------------------------------------------
//TRH033M Command Define
//------------------------------------------------------------------------------
#define COM_TRH031M_SUPPORT_ALL				0xFA
#define COM_TRH031M_REG_READ				0xFB
#define COM_TRH031M_REG_WRITE				0xFC
#define COM_TRH031M_INT_PAR					0xFD
#define COM_TRH031M_INT_SER					0xFE

//------------------------------------------------------------------------------
//TRH033M Functions
//------------------------------------------------------------------------------
void TRH031M_SUPPORT_ALL(void);

//------------------------------------------------------------------------------
//ISO14443A Command Define
//------------------------------------------------------------------------------
#define COM_ISO14443A_REG				0xA1
#define COM_ISO14443A_REQA				0x26
#define COM_ISO14443A_WUPA				0x52
#define COM_ISO14443A_AntiCollison_LVEL1		0x93
#define COM_ISO14443A_AntiCollison_LVEL2		0x95
#define COM_ISO14443A_AntiCollison_LVEL3		0x97
#define COM_ISO14443A_SELECT_LVEL1			0x94
#define COM_ISO14443A_SELECT_LVEL2			0x96
#define COM_ISO14443A_SELECT_LVEL3			0x98
#define COM_ISO14443A_HLTA				0x50
#define COM_ISO14443A					0xF0
#define COM_ISO14443A_LOOP				0xF1

//------------------------------------------------------------------------------
//ISO14443A Fucntions
//------------------------------------------------------------------------------
void ISO14443A_REG(void);
unsigned char  ISO14443A_REQA(unsigned char  Command);
unsigned char  ISO14443A_AntiCollision(unsigned char  Command);
unsigned char  ISO14443A_SELECT(unsigned char  Command);
void ISO14443A_HALT(unsigned char  Command);
void ISO14443A(void);
void ISO14443A_LOOP(void);
	

//------------------------------------------------------------------------------
//ISO14443B Command Define
//------------------------------------------------------------------------------
#define COM_ISO14443B_REG				0xA2
#define COM_ISO14443B_REQB				0x00
#define COM_ISO14443B_WUPB				0x08
#define COM_ISO14443B_ATTRIB				0x1D
#define COM_ISO14443B_HLTA				0x50
#define COM_ISO14443B					0xF0
#define COM_ISO14443B_LOOP				0xF1

//------------------------------------------------------------------------------
//ISO14443B Fucntions
//------------------------------------------------------------------------------
void ISO14443B_REG(void);
unsigned char  ISO14443B_REQB(unsigned char  Commad);
unsigned char  ISO14443B_ATTRIB(unsigned char  Command);
unsigned char  ISO14443B_HLTB(unsigned char  Command);
void ISO14443B(void);
void ISO14443B_LOOP(void);

//------------------------------------------------------------------------------
//ISO15693 Flag Define
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
//ISO15693 Command Define
//------------------------------------------------------------------------------
#define COM_ISO15693_REG							0xA3
#define COM_ISO15693_INVENTORY						0x01
#define COM_ISO15693_STAYQUIET						0x02
#define COM_ISO15693_READSINGLEBLOCK				0x20
#define COM_ISO15693_WRITESINGLEBLOCK				0x21
#define COM_ISO15693_LOCKBLOCK						0x22
#define COM_ISO15693_READMULTIPLEBLOCKS				0x23
#define COM_ISO15693_WRITEMULTIPLEBLOCKS			0x24
#define COM_ISO15693_SELECT							0x25
#define COM_ISO15693_RESETTOREADY					0x26
#define COM_ISO15693_WRITEAFI						0x27
#define COM_ISO15693_LOCKAFI						0x28
#define COM_ISO15693_WRITEDSFID						0x29
#define COM_ISO15693_LOCKDSFID						0x2A
#define COM_ISO15693_GETSYSTEMINFORMATION			0x2B
#define COM_ISO15693_GETMULTIPLEBLOCKSECURITYSTATUS	0x2C
#define COM_ISO15693								0xF0
#define COM_ISO15693_LOOP							0xF1

//------------------------------------------------------------------------------
//ISO15693 Fucntions
//------------------------------------------------------------------------------
void ISO15693_REG(void);
void ISO15693_INVENTORY(unsigned char  *PARAM);
void ISO15693_STAYQUIET(unsigned char  *PARAM);
void ISO15693_READ_SINGLE_BLOCK(unsigned char  *PARAM);
void ISO15693_WRITE_SINGLE_BLOCK(unsigned char  *PARAM);
void ISO15693_LOCK_BLOCK(unsigned char  *PARAM);
void ISO15693_READ_MULTIPLE_BLOCKS(unsigned char  *PARAM);
void ISO15693_SELECT(unsigned char  *PARAM);
void ISO15693_RESETTOREADY(unsigned char  *PARAM);
void ISO15693_WITE_AFI(unsigned char  *PARAM);
void ISO15693_LOCK_AFI_BLOCK(unsigned char  *PARAM);
void ISO15693_WITE_DSFID(unsigned char  *PARAM);
void ISO15693_LOCK_DSFID(unsigned char  *PARAM);
void ISO15693_GET_SYSTEM_INFORMATION(unsigned char  *PARAM);			
void ISO15693_GET_MULTIPLE_BLOCKSE_CURITY_STATUS(unsigned char  *PARAM);		
void ISO15693_UID(unsigned char  SELECT);
void ISO15693_EOF(void);
void ISO15693(void);
void ISO15693_LOOP(void);


//------------------------------------------------------------------------------
//Tag-it Command Define
//------------------------------------------------------------------------------
#define COM_TAGIT_REG					0xA4
#define COM_TAGIT_GET_BLOCK				0x01
#define COM_TAGIT_GET_VERSION				0x03
#define COM_TAGIT_PUT_BLOCK				0x05
#define COM_TAGIT_PUT_BLOCK_LOCK			0x07
#define COM_TAGIT_LOCK_BLOCK				0x08
#define COM_TAGIT_SID_POLL				0x0A
#define COM_TAGIT_QUIET					0x0B
#define COM_TAGIT					0xF0
#define COM_TAGIT_LOOP					0xF1

//------------------------------------------------------------------------------
//Tag-it Fucntions
//------------------------------------------------------------------------------
void Tagit_REG(void);
void TAGIT_GET_BLOCK(unsigned char  *PARAM);
void TAGIT_GET_VERSION(unsigned char  *PARAM);
void TAGIT_PUT_BLOCK(unsigned char  *PARAM);			
void TAGIT_PUT_BLOCK_LOCK(unsigned char  *PARAM);
void TAGIT_LOCK_BLOCK(unsigned char  *PARAM);
void TAGIT_UID(void);
void TAGIT(void);
void TAGIT_LOOP(void);



//------------------------------------------------------------------------------
//UART variable
//------------------------------------------------------------------------------








//------------------------------------------------------------------------------
//etc..variable
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
//TRH033M Interface variable
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//each other TAG UID& Reseponse variable
//------------------------------------------------------------------------------
//ISO14443A TAG Response Variable
	
//ISO14443B TAG Response Variable

//ISO15693 TAG Response Variable

//Tag-it TAG Response Variable

	

#endif
