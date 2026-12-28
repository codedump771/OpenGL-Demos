#version 460 core 

uniform mat4 view;

out vec4 frag_color;

in vec3 eye_position;
in vec3 eye_normal;

vec3 ligh_position = vec3(1.2f, 1.0f, 2.0f);
vec3 specular = vec3(1.0f, 1.0f, 1.0f);
vec3 diffuse = vec3(0.7f, 0.6f, 0.5f);
vec3 ambient = vec3(0.7f, 0.0f, 0.0f);

vec3 specular_ref = vec3(1.0f, 1.0f, 1.0f);
vec3 diffuse_ref = vec3(1.0f, 0.5f, 0.0f);
vec3 ambient_ref = vec3(1.0f, 1.0f, 1.0f);
float specular_exponent = 100.0f;

void main() {
    vec3 ambient_intensity = ambient * ambient_ref;

    vec3 light_position_eye = vec3(view * vec4(ligh_position, 1.0f));
    vec3 distance_to_light_eye = light_position_eye - eye_position;
    vec3 direction_to_light_eye = normalize(distance_to_light_eye);
    float dot_prod = dot(direction_to_light_eye, eye_normal);
    dot_prod = max(dot_prod, 0.0f);

    vec3 diffuse_intensity = diffuse * diffuse_ref * dot_prod;

    vec3 reflection_eye = reflect(-direction_to_light_eye, eye_normal);
    vec3 surface_to_viewer_eye = normalize(-eye_position);
    float dot_prod_specular = dot(reflection_eye, surface_to_viewer_eye);
    dot_prod_specular = max(dot_prod_specular, 0.0f);
    float specular_factor = pow(dot_prod_specular, specular_exponent);
    
    vec3 specular_intensity = specular * specular_ref * specular_factor;
    
    frag_color = vec4(specular_intensity + diffuse_intensity + ambient_intensity, 1.0f);
}