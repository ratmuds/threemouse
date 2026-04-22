#include "MotionController.h"
#include "Config.h"
#include <math.h>

void MotionController_Init(void) {
    // Initialization code
}

void MotionController_Update(MagData_t mag1, MagData_t mag2, MagData_t mag3, MotionData_t *outData) {
    // mag1 = bottom
    // mag2 = top left
    // mag3 = top right

    float Tx = (mag1.x + mag2.x + mag3.x) / 3.0f;
    float Ty = (mag1.y + mag2.y + mag3.y) / 3.0f;
    float Tz = (mag1.z + mag2.z + mag3.z) / 3.0f;

    float Rx = sqrtf(3.0f) * (mag2.z + mag3.z - 2.0f * mag1.z) / 3.0f;
    float Ry = mag3.z - mag2.z;
    
    // Rz: twist estimate from the x/y sensor positions
    float posY1 = -1.0; float posX1 = 0.0;
    float posY2 = 0.5; float posX2 = -0.866;
    float posY3 = 0.5; float posX3 = 0.866;
    
    float Rz = (posX1 * mag1.y - posY1 * mag1.x) + 
               (posX2 * mag2.y - posY2 * mag2.x) + 
               (posX3 * mag3.y - posY3 * mag3.x);

    // Apply deadzones and gains (simplified)
    if(fabs(Tx) < DEAD_T) Tx = 0; else Tx -= (Tx > 0 ? DEAD_T : -DEAD_T);
    if(fabs(Ty) < DEAD_T) Ty = 0; else Ty -= (Ty > 0 ? DEAD_T : -DEAD_T);
    if(fabs(Tz) < DEAD_T) Tz = 0; else Tz -= (Tz > 0 ? DEAD_T : -DEAD_T);
    
    if(fabs(Rx) < DEAD_R) Rx = 0; else Rx -= (Rx > 0 ? DEAD_R : -DEAD_R);
    if(fabs(Ry) < DEAD_R) Ry = 0; else Ry -= (Ry > 0 ? DEAD_R : -DEAD_R);
    if(fabs(Rz) < DEAD_R) Rz = 0; else Rz -= (Rz > 0 ? DEAD_R : -DEAD_R);

    outData->tx = (int16_t)(Tx * GAIN_T[0] * SIGN_AXIS[0]);
    outData->ty = (int16_t)(Ty * GAIN_T[1] * SIGN_AXIS[1]);
    outData->tz = (int16_t)(Tz * GAIN_T[2] * SIGN_AXIS[2]);
    
    outData->rx = (int16_t)(Rx * GAIN_R[0] * SIGN_AXIS[3]);
    outData->ry = (int16_t)(Ry * GAIN_R[1] * SIGN_AXIS[4]);
    outData->rz = (int16_t)(Rz * GAIN_R[2] * SIGN_AXIS[5]);
}
