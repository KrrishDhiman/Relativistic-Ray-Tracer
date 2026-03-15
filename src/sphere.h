#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"

vec3 hsv_to_rgb(double h, double s, double v) {
    double c = v * s;
    double x = c * (1 - std::abs(std::fmod(h / 60.0, 2) - 1));
    double m = v - c;
    if (h < 60) return {c+m, x+m, m};
    if (h < 120) return {x+m, c+m, m};
    if (h < 180) return {m, c+m, x+m};
    if (h < 240) return {m, x+m, c+m};
    if (h < 300) return {x+m, m, c+m};
    return {c+m, m, x+m};
}

vec3 wave_to_rgb(double w) {
    if (w < 380.0 || w > 780.0) return vec3(0,0,0); // Outside visible spectrum
    double h; 
    // Linear approximation of the paper's Hue-Wavelength graph
    if      (w >= 780) h = 0.0;                       // Deep Infrared limit
    else if (w >= 650) h = 0.0;                       // Pure Red
    else if (w >= 570) h = 60.0 * (650.0 - w) / 80.0; // Red-Yellow
    else if (w >= 570) h = 60 * (650 - w) / 80.0; // Red->Yellow
    else if (w >= 510) h = 60 + 60 * (570 - w) / 60.0; // Yellow->Green
    else if (w >= 495) h = 120 + 60 * (510 - w) / 15.0; // Green->Cyan
    else if (w >= 485) h = 180 + 60 * (495 - w) / 10.0; // Cyan->Blue
    else h = 240 + 60 * (485 - w) / 85.0; // Blue->Magenta
    return hsv_to_rgb(h, 1.0, 1.0);
}

class sphere : public hittable {
  public:
    sphere(const point3& center, double radius, const color& albedo, const vec3& velocity) :
     center(center), radius(std::fmax(0,radius)), albedo(albedo), velocity(velocity) {}


    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        vec3 transformed_dir;
        vec3 oc_prime;
        double denominator;
        double v_sq = velocity.length_squared();

        if (v_sq > 1e-20) {
            double gamma = 1.0 / std::sqrt(1.0 - v_sq);
            double vdotr = dot(velocity, r.direction());
            denominator = gamma * (1.0 - vdotr);

            vec3 numerator = r.direction() + (gamma - 1.0) * (vdotr / v_sq) * velocity - gamma * velocity;
            transformed_dir = numerator / denominator;

            vec3 oc = r.origin() - center;
            oc_prime = oc + (gamma - 1.0) * (dot(oc, velocity) / v_sq) * velocity;
    }   else {
            transformed_dir = r.direction();
            oc_prime = r.origin() - center;
            denominator = 1.0;
        }

        double a = transformed_dir.length_squared();
        double half_b = dot(oc_prime, transformed_dir);
        double c = oc_prime.length_squared() - radius * radius;

        double discriminant = half_b * half_b - a * c;
        if (discriminant < 0)
            return false;

        double sqrtd = std::sqrt(discriminant);

        double root_rest = (-half_b - sqrtd) / a;
        double root = root_rest / denominator;

        if (!ray_t.surrounds(root)) {
            root_rest = (-half_b + sqrtd) / a;
            root = root_rest / denominator;
            if (!ray_t.surrounds(root))
                return false;
        }   

        rec.t = root;
        rec.p = r.at(rec.t);
    
        vec3 center_at_t = center + velocity * rec.t;
        rec.normal = (rec.p - center_at_t) / radius;

        

 double shift_factor = 1.0;
    if (v_sq > 1e-20) {
        double gamma = 1.0 / std::sqrt(1.0 - v_sq);
        // Formula: lambda_observed = lambda_source * gamma * (1 + v . r)
        shift_factor = gamma * (1.0 + dot(velocity, unit_vector(r.direction())));
    }

    // Map albedo channels to paper's approximate source wavelengths: R=650nm, G=510nm, B=485nm
    vec3 cR = wave_to_rgb(650.0 * shift_factor);
    vec3 cG = wave_to_rgb(510.0 * shift_factor);
    vec3 cB = wave_to_rgb(485.0 * shift_factor);

    // Sum the contributions
    rec.colour =  albedo.x() * cR + albedo.y() * cG + albedo.z() * cB;

        rec.velocity = velocity;

        return true;
    }

  private:
    point3 center;
    double radius;
    color albedo;
    vec3 velocity;
};



#endif