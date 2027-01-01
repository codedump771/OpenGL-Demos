#version 460 core 

uniform mat4 view;

out vec4 frag_color;

in vec3 frag_position;
in vec3 normal;

vec3 light_position = vec3(1.2f, 1.0f, 2.0f);
vec3 specular = vec3(0.2f, 0.2f, 0.2f);
vec3 diffuse = vec3(0.7f, 0.7f, 0.7f);
vec3 ambient = vec3(0.6f, 0.6f, 0.6f);

vec3 specular_ref = vec3(0.2f, 0.2f, 0.2f);
vec3 diffuse_ref = vec3(1.0f, 0.5f, 0.0f);
vec3 ambient_ref = vec3(1.0f, 1.0f, 1.0f);
float specular_exponent = 128.0f;

void main() {
    vec3 ambient_component = ambient * ambient_ref;

    vec3 light_direction = normalize(light_position - frag_position);
    float dot_prod = max(dot(light_direction, normal), 0.0f);
    vec3 diffuse_component = diffuse * diffuse_ref * dot_prod;

    vec3 view_direction = normalize(-frag_position); // -light_position since we are in view space
    vec3 halfway = normalize(view_direction + light_direction);
    dot_prod = max(dot(halfway, normal), 0.0f);
    vec3 specular_component = specular * specular_ref * pow(dot_prod, specular_exponent * 4.0f);
    frag_color = vec4(ambient_component + diffuse_component + specular_component, 1.0f);
}