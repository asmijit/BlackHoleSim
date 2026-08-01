#version 460 core

out vec4 FragColor;
uniform vec3 uCameraPosition;
uniform vec2 uResolution;
uniform float uVerticalFov;
uniform float uGravitationalConstant;
//uniform float uSpeedOfLight;
uniform float uBlackHoleMass;
uniform float uStepSize;
uniform int uMaxSteps;

struct RayState
{
    vec3 position;
    vec3 momentum;
    bool escaped;
    bool captured;
    int steps;
};

// float schwarzschildRadius()
// {
//     return
//         2.0 * uGravitationalConstant * uBlackHoleMass /
//         (uSpeedOfLight * uSpeedOfLight);
// }

vec3 generatePrimaryRay()
{
    vec2 uv = gl_FragCoord.xy / uResolution;
    vec2 ndc = uv * 2.0 - 1.0;
    float aspectRatio = uResolution.x / uResolution.y;
    float scale = tan(radians(uVerticalFov) * 0.5);

    return normalize(
        vec3(
            ndc.x * aspectRatio * scale,
            ndc.y * scale,
            -1.0
        )
    );
}

vec3 computeAcceleration(vec3 position)
{
    float r = length(position);

    return
        -uGravitationalConstant *
        uBlackHoleMass *
        position /
        (r * r * r);
}

RayState integrateRay(vec3 origin, vec3 momentum)
{
    vec3 position = origin;
    RayState result;
    result.escaped = false;
    result.captured = false;
    result.steps = 0;

    for (int i = 0; i < uMaxSteps; ++i)
    {
        position += momentum * uStepSize;
        result.steps = i + 1;

        float r = length(position);

        vec3 acceleration = computeAcceleration(position);
        const float gravityStrength = 0.3;

        momentum += gravityStrength * acceleration * uStepSize;
        momentum = normalize(momentum);

        if (length(position) > 100.0)
        {
            result.escaped = true;
            break;
        }
    }

    result.position = position;
    result.momentum = momentum;
    return result;
}

vec3 sampleEnvironment(vec3 direction)
{
    vec3 skyDirection = normalize(direction);
    float u =
        atan(skyDirection.z, skyDirection.x)
        / (2.0 * 3.14159265);

    float v =
        acos(skyDirection.y)
        / 3.14159265;
    u += 0.5;
    float checkerSize = 20.0;

    float x =
        floor(u * checkerSize);

    float y =
        floor(v * checkerSize);

    float checker =
        mod(x + y, 2.0);

    vec3 color =
        mix(
            vec3(0.1, 0.1, 0.1),
            vec3(0.9, 0.9, 0.9),
            checker
        );

    return color;
}

void main()
{
    vec3 rayDirection = generatePrimaryRay();

    RayState ray =
        integrateRay(
            uCameraPosition,
            rayDirection
        );


    FragColor = vec4(sampleEnvironment(ray.momentum), 1.0);
}
