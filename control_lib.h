/* 
 * File:   control_lib.h
 * Author: sumca
 *
 * Created on November 29, 2026, 12:50 PM
 */

#ifndef CONTROL_LIB_H
#define	CONTROL_LIB_H

#ifdef	__cplusplus
extern "C" {
#endif

    void control_init(void);
    uint16_t control_ReadVolume(void);
    uint16_t control_ReadDistortion(void);
    uint16_t control_ReadSpeed(void);
    bool control_ButtonPressed(int button_num);
    bool control_Debounce(int button_num);
    void control_Update(void);


#ifdef	__cplusplus
}
#endif

#endif	/* CONTROL_LIB_H */

