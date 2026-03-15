// Ray-Tracer.cpp : Defines the entry point for the application.
//

#include "src/rtweekend.h"

#include "src/camera.h"
#include "src/hittable.h"
#include "src/hittable_list.h"
#include "src/sphere.h"

int main()
{
    // Image

    hittable_list world;

    world.add(make_shared<sphere>(point3(0,0,-1), 0.5, color(.0,.0,1.0), vec3(0,0,0.1)));
//  world.add(make_shared<sphere>(point3(0.5,0,-3), 0.5, color(0.0,0.0,1.0), vec3(0.0,0.0,0.0)));
    world.add(make_shared<sphere>(point3(0,-100.5,-1), 100, color(0.2,1.0,0.1), vec3(0.0,0.0,0.0)));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width  = 360;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;

    cam.render(world);
}
