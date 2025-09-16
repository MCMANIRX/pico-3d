
#include <cmath>
#include <string.h>
#include "inc/3d.h"
#include "inc/types.h"

#define SIZE 153600

#define COLOR_DEFAULT 0xff


struct Light {

    u8 color = COLOR_DEFAULT;
    float intensity = 1.0f;

    Light(u8 color = COLOR_DEFAULT,float intensity = 1.0f):color(color),intensity(intensity){}

};

struct SunLight : public Light{

    v3 position = {0,0,0};
    v3 direction = {0,0,0};

    SunLight(v3 position = {0,0,0},v3 direction = {0,0,0},u8 color = COLOR_DEFAULT,float intensity = 1.0f):Light(color,intensity),position(position),direction(direction){}


};

class Scene3D {

    public:

    float fov ;
    float fov_rad;
    float aspectRatio ;
    float z_near;
    float z_far;

    mat4 projMat;
    Light ambientLight;

        Scene3D(
            float fov = 90.0f,
            float fov_rad = 1.0f,
            float aspectRatio = 480.0f/640.0f,
            int z_near = 0.001,
            int z_far = 1000

        ):  fov(fov),
            fov_rad(fov_rad),
            aspectRatio(aspectRatio),
            z_near(z_near),
            z_far(z_far){

                constructDefaultProjMat();
                ambientLight = Light(COLOR_DEFAULT, 0.5f);
            }
        
        mat4 constructDefaultProjMat() {
            projMat[0][0] = aspectRatio * fov_rad;
            projMat[1][1] = 1.0f / tanf(fov * 0.5f / 180.0f * M_PI);
            projMat[2][2] = z_far / (z_far - z_near);
            projMat[2][3] = 1.0f;
            projMat[3][2] = (-z_far * z_near) / (z_far - z_near);
            return projMat;
        }


        void applyLighting(u8 * framebuffer) {

            memset(framebuffer, (u8)round(ambientLight.color * ambientLight.intensity),SIZE);
        }
            
        };

