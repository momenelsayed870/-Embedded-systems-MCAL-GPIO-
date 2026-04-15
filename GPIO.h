/* 
 * File:   GPIO.h
 * Author: momen
 *
 * Created on 27. Februar 2024, 23:13
 */

#ifndef GPIO_H
#define	GPIO_H

/*Includes*/
//#include "../proc/pic18f4620.h"
#include "../MCAL.h"
#include <xc.h>
#include "../Device_config.h"
#include "../std_types.h"

/*Macro Functions */
#define HWREG(x)  *((volatile uint8 *)(x))
#define Set_Bit(REG,POS) (REG|=(1<<POS))
#define Clr_Bit(REG,POS) (REG&=~(1<<POS))
#define Toggle_Bit(REG,POS) (REG^=(1<<POS))
#define Read_Bit(REG,POS) ((REG>>POS)&1)
/*Type defs*/

typedef enum {
    Pin0=0,
    Pin1, 
    Pin2,
    Pin3,
    Pin4,
    Pin5,
    Pin6,
    Pin7,
}Pin_Index;
typedef enum {
    PortA=0,
    PortB, 
    PortC,
    PortD,
    PortE
}Port_Index;


/*Macro Definitions*/

#define High 0x01
#define Low  0x00

#define On   0x01
#define Off  0x00

#define Active 0x01
#define Idle   0x00


#define Input 0x01
#define Output  0x00

#define Port_Max_Num 5
#define Pin_Max_Num 8

#define Enable 0x01
#define Dicable 0x00
 

#define GPIO_Pin_Conf Enable
#define GPIO_Port_Conf Enable
/*Functions Declarations*/
Std_Return_Type GPIO_Pin_Direction_Intialize(const Pin_Config *Pin_Config);
Std_Return_Type GPIO_Pin_Get_Direction(const Pin_Config *Pin_Config,uint8 *dir);
Std_Return_Type GPIO_Pin_Write_Logic(const Pin_Config *Pin_Config,uint8 log);
Std_Return_Type GPIO_Pin_Read_Logic(const Pin_Config *Pin_Config,uint8 *log);
Std_Return_Type GPIO_Pin_Toggle_Logic(const Pin_Config *Pin_Config);
Std_Return_Type GPIO_Pin_Intialize(const Pin_Config *Pin_Config);

Std_Return_Type GPIO_Port_direction_intialize(const Port_Index Port, uint8 dir);
Std_Return_Type GPIO_Port_Get_Direction(const Port_Index Port,uint8 *dir);
Std_Return_Type GPIO_Port_Write_Logic(const Port_Index Port,uint8 log);
Std_Return_Type GPIO_Port_Read_Logic(const Port_Index Port,uint8 *log);
Std_Return_Type GPIO_Port_Toggle_Logic(const Port_Index Port);

#endif	/* GPIO_H */
