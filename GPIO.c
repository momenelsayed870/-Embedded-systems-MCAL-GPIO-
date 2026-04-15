/* 
 * File:   GPIO.h
 * Author: momen
 *
 * Created on 27. Februar 2024, 23:11
 */
#include "GPIO.h"
volatile uint8 *Tris_Regs[]={&TRISA,&TRISB,&TRISC,&TRISD,&TRISE};
volatile uint8 *Port_Regs[]={&PORTA,&PORTB,&PORTC,&PORTD,&PORTE};
volatile uint8 *Lat_Regs[]={&LATA,&LATB,&LATC,&LATD,&LATE};
/**
 * 
 * @param Pin_Config Pin_Config pointer to the configuration of the pin
 * @return the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
#if(GPIO_Pin_Conf==Enable)

Std_Return_Type GPIO_Pin_Direction_Intialize(const Pin_Config *Pin_Config)
{
    Std_Return_Type ret= E_Ok;
    if(NULL==Pin_Config&&Pin_Config->Pin>=Pin_Max_Num)
        ret = E_Nok;
    else
    {
        if(Pin_Config->direction==Input)
        {
            Set_Bit(*Tris_Regs[Pin_Config->Port],Pin_Config->Pin);
        }
        else if(Pin_Config->direction==Output)
            Clr_Bit(*Tris_Regs[Pin_Config->Port],Pin_Config->Pin);
        else
            ret=E_Nok;
    }   
        return ret;
}
/**
 * 
 * @param Pin_Config Pin_Config pointer to the configuration of the pin
 * @param dir
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Pin_Get_Direction(const Pin_Config *Pin_Config,uint8 *dir)
{
    Std_Return_Type ret= E_Ok;
    if((NULL==Pin_Config||NULL==dir)&&(Pin_Config->Pin>=Pin_Max_Num))
        ret = E_Nok;
    else
    {   
        *dir=Read_Bit(*Tris_Regs[Pin_Config->Port],Pin_Config->Pin);
    }  
     return ret;
}
/**
 * 
 * @param Pin_Config Pin_Config pointer to the configuration of the pin
 * @param log
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Pin_Write_Logic(const Pin_Config *Pin_Config,uint8 log)
{
    Std_Return_Type ret= E_Ok;
    if(NULL==Pin_Config&&Pin_Config->Pin>=Pin_Max_Num)
        ret = E_Nok;
    else
    {   
        uint8 Dir=Read_Bit(*Tris_Regs[Pin_Config->Port],Pin_Config->Pin);
        if(Dir==Input)
            return ret;
        else
        {
            switch(log)
            {
                case High:
                    Set_Bit(*Lat_Regs[Pin_Config->Port],Pin_Config->Pin);
                    break;
                case Low:
                    Clr_Bit(*Lat_Regs[Pin_Config->Port],Pin_Config->Pin);
                    break;
                default:
                    ret = E_Nok;
            }
        }
    }  
    return ret; 
}
/*
 * 
 * @param Pin_Config Pin_Config pointer to the configuration of the pin
 * @param log
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Pin_Read_Logic(const Pin_Config *Pin_Config,uint8 *log)
{
    Std_Return_Type ret= E_Ok;
    if((NULL==Pin_Config||NULL==log)&&Pin_Config->Pin>=Pin_Max_Num)
        ret = E_Nok;
    else
    {          
        *log=Read_Bit(*Port_Regs[Pin_Config->Port],Pin_Config->Pin);
    }  
    return ret;    
}
/**
 * 
 * @param Pin_Config pointer to the configuration of the pin
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Pin_Toggle_Logic(const Pin_Config *Pin_Config)
{
    Std_Return_Type ret= E_Ok;
    if(NULL==Pin_Config&&Pin_Config->Pin>=Pin_Max_Num)
        ret = E_Nok;
    else
    {   
        if(Pin_Config->direction==Output)
            Toggle_Bit(*Lat_Regs[Pin_Config->Port],Pin_Config->Pin);
        else 
        {
            return ret;    
        }
    }  
    return ret;    
}

Std_Return_Type GPIO_Pin_Intialize(const Pin_Config *Pin_Config)
{
    Std_Return_Type ret= E_Ok;
    if(NULL==Pin_Config&&Pin_Config->Pin>=Pin_Max_Num)
        ret = E_Nok;
    else
    {   
       ret = GPIO_Pin_Direction_Intialize(Pin_Config);
       ret = GPIO_Pin_Write_Logic(Pin_Config,Pin_Config->logic);
    }  
    return ret;     
}
#endif
/**
 * 
 * @param Port  pointer to the configuration of the port
 * @param dir
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
#if(GPIO_Port_Conf==Enable)
Std_Return_Type GPIO_Port_direction_intialize(const Port_Index Port,uint8 dir)
{
    Std_Return_Type ret= E_Ok;
    if(Port>=Port_Max_Num)
        ret = E_Nok;
    else
    {       
        *Tris_Regs[Port]=dir;
    }  
    return ret;    
}
/**
 * 
 * @param Port pointer to the configuration of the port
 * @param log
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Port_Get_Direction(const Port_Index Port,uint8 *dir)
{
    Std_Return_Type ret= E_Ok;
    if(NULL==dir)
        ret = E_Nok;
    else
    {   
       *dir = *Tris_Regs[Port];
    } 
    return ret;
}
/**
 * 
 * @param Port pointer to the configuration of the port
 * @param log
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Port_Write_Logic(const Port_Index Port,uint8 log)
{
    Std_Return_Type ret= E_Ok;
    if(Port>=Port_Max_Num)
        ret = E_Nok;
    else
    {   
        *Lat_Regs[Port]=log;
    }  
    return ret;    
}
/**
 * 
 * @param Port pointer to the configuration of the port
 * @param log
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Port_Read_Logic(const Port_Index Port,uint8 *log)
{
    Std_Return_Type ret= E_Ok;
    if(Port>=Port_Max_Num||NULL==log)
        ret = E_Nok;
    else
    {   
        *log=*Lat_Regs[Port];
    }  
    return ret;    
}
/**
 * 
 * @param Port pointer to the configuration of the port
 * @return  the statues of the function 
 *         E_Ok: if the function operate sucsessfully 
 *         E_Nok: if the function operate unsucsessfully 
 */
Std_Return_Type GPIO_Port_Toggle_Logic(const Port_Index Port)
{
    Std_Return_Type ret= E_Ok;
    if(Port>=Port_Max_Num)
        ret = E_Nok;
    else
    {
        *Lat_Regs[Port]^=0xff;
    }     
    return ret;    
}
#endif
