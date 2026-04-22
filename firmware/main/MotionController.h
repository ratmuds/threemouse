#ifndef MOTION_CONTROLLER_H_
#define MOTION_CONTROLLER_H_

#include <stdint.h>

typedef struct {
    float x;
    float y;
    float z;
} MagData_t;

typedef struct {
    int16_t tx;
    int16_t ty;
    int16_t tz;
    int16_t rx;
    int16_t ry;
    int16_t rz;
} MotionData_t;

void MotionController_Init(void);
void MotionController_Update(MagData_t mag1, MagData_t mag2, MagData_t mag3, MotionData_t *outData);

#endif
