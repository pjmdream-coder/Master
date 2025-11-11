#include "..\deviceIO.h"

U8 close_res,open_res,mag_flag,mag_check;
U32 door_open_time;
unsigned int door1_state=0;
unsigned int door1_master=1;

 
void motor_init(void)
{    
  if(door1_master==1)
  {
  U8 i;
  Buz_open();
  Motor_run_open  
	
  while(1)
  {
    open_res=Chk_open(); 
    close_res=Chk_close();
    if((open_res)&&(!close_res))
    {
      Motor_stop
      break;
    }
  }
  								
  Motor_stop
  Buz_open();
  Motor_run_close  
	 
  while(1)
  {
    open_res=Chk_open(); 
    close_res=Chk_close();
    if((!open_res)&&(close_res))
    {
      Motor_stop
      break;
    }
  }
  								
  Motor_stop 
  Buz_close();
	 
  DEV_WaitMS(5000);
  
  Buz_open();
  
  open_res=Chk_open(); 
  close_res=Chk_close();
  //if close position  passed , move to close position
  
  if((open_res)&&(close_res))
  {
    while(1)
    {
      Motor_run_open
      Delay(200);
      Motor_stop;
      DEV_WaitMS(200);
      open_res=Chk_open(); 
      close_res=Chk_close();
      if((!open_res)&&(close_res))
      {
        //Motor_stop;
        Motor_run_open
        Delay(200);
        Motor_stop;
        break;
      }
    }
    Buz_close();
  }
  }
}


U8 door_open(void)
{
  detect_disconect1();
  display_squre(10,4,"DOOR OPEN"); 
  if(door1_master==1)
  {
   
  U16 tmp,i;
  U8 door_error = 0;
  unsigned long magnetic_error = 0;

  door1_state=1;
  
  Motor_run_open	//close 상태이면	
  while(1)
  {
    close_res=Chk_close();
    open_res=Chk_open();
    magnetic_error=magnetic_error+1; 
    delay_long(1);
    
    if((open_res)&&(!close_res))
    {
      DEV_WaitMS(10);
      Motor_stop
      mag_flag=1;
      break;
    }
    
    if(magnetic_error > 50000)
    {
      door_error = 1;
      break;
    }
    
  }
  //end while(1)			

  DEV_WaitMS(5000);//jm 	
      
  open_res=Chk_open(); 
  close_res=Chk_close();
  
  if((open_res)&&(close_res))
  {
    while(1)
    {
      Motor_run_close
      DEV_WaitMS(20);
      Motor_stop;
      DEV_WaitMS(200);
      open_res=Chk_open(); 
      close_res=Chk_close();
      if((open_res)&&(!close_res))
      {
        Motor_run_close
        Delay(20);
        Motor_stop;
        break;
      }
    }
    //Buz_open();
  }
  return door_error;
  }
}
	
		
U8 door_close(void)
{
  detect_disconect1(); 
  if(door1_master==1)
  {
  char res,i,tmp;
  U16 magnetic_error = 0;  
  U8 door_error = 0;  
  door1_state=0;
   
  
  if(mag_flag)
  {
    while(1)
    {
      mag_check=Chk_position();
      magnetic_error=magnetic_error+1;
      delay_long(1);
      if(!mag_check)
      {
	for(i=0;i<5;i++)DEV_WaitMS(200);
	mag_check=Chk_position();

	if(!mag_check)
	{
	  //Buz_position();
	  break;
        }       
      }
      if(magnetic_error > 50000)
      {
        door_error = 1;
        goto skw;
      }       
    }
    //end while(1)
    DEV_WaitMS(200);
    Motor_run_close	//close 상태이면			   
    while(1)
    {
      open_res=Chk_open(); 
      close_res=Chk_close();
      if((!open_res)&&(close_res))
      {
	Motor_stop
	mag_flag=0;
	break;
      } 
    }	
	
    for(i=0;i<5;i++)DEV_WaitMS(200);
    
    open_res=Chk_open(); 
    close_res=Chk_close();
    
    if((open_res)&&(close_res))
    {				 
      while(1)
      {
        Motor_run_open
        Delay(200);
        
        Motor_stop;
        DEV_WaitMS(200);
        
        open_res=Chk_open(); 
        close_res=Chk_close();
        
        if((!open_res)&&(close_res))
        {
          Motor_run_open
          Delay(200);
          Motor_stop;
          break;
        }
      }
    }
    for(tmp=0;tmp>10;tmp++)DEV_WaitMS(5000);//jm
skw:    return door_error;
  }    
  }
}