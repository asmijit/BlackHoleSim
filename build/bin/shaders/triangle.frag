#version 460 core

out vec4 FragColor;
uniform vec3 uCameraPosition;
uniform vec2 uResolution;
uniform float uVerticalFov;
uniform float uGravitationalConstant;
uniform float uBlackHoleMass;
uniform float uStepSize;
uniform int uMaxSteps;
uniform float uEventHorizonRadius;
uniform float uInfluenceRadius;

struct RayState
{
    vec3 position;
    vec3 momentum;
    bool escaped;
    bool captured;
    int steps;
};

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

vec3 computeMomentumDerivative(vec3 position)
{
    float radius = length(position);

    return
        -uGravitationalConstant *
        uBlackHoleMass *
        position /
        (radius * radius * radius);
}

RayState integrateRay(vec3 origin, vec3 momentum)
{
    vec3 position = origin;
    RayState result;
    result.escaped = false;
    result.captured = false;
    result.steps = 0;

    const float gravityStrength = 0.3;

    for (int i = 0; i < uMaxSteps; ++i)
    {
        vec3 k1Position = normalize(momentum);

        vec3 k1Momentum =
            gravityStrength *
            computeMomentumDerivative(position);

        vec3 midpointPosition =
            position +
            0.5 * uStepSize * k1Position;

        vec3 midpointMomentum =
            momentum +
            0.5 * uStepSize * k1Momentum;

        vec3 k2Position =
            normalize(midpointMomentum);

        vec3 k2Momentum =
            gravityStrength *
            computeMomentumDerivative(midpointPosition);

        position +=
            uStepSize *
            k2Position;

        momentum +=
            uStepSize *
            k2Momentum;

        momentum =
            normalize(momentum);

        result.steps = i + 1;
        if (length(position) <= uEventHorizonRadius)
        {
            result.captured = true;
            break;
        }
        float diskRadius = length(position.xz);

        if (
            abs(position.y) < 0.03 &&
            diskRadius > 1.4 &&
            diskRadius < 2.8
        )
        {
            break;
        }
        if (length(position) > uInfluenceRadius)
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
    direction = normalize(direction);

    float t = 0.5 * (direction.y + 1.0);

    vec3 sky =
        mix(
            vec3(0.01, 0.01, 0.02),
            vec3(0.02, 0.04, 0.08),
            t
        );

    float noise =
        fract(
            sin(
                dot(
                    direction.xy,
                    vec2(127.1, 311.7)
                )
            ) * 43758.5453123
        );

    float star =
        smoothstep(
            0.9985,
            1.0,
            noise
        );

    return sky + star * vec3(8.0);
}

vec3 sampleAccretionDisk(vec3 position)
{
    float radius = length(position.xz);

    if (radius < 1.4 || radius > 2.8)
    {
        return vec3(0.0);
    }

    float ring =
        smoothstep(1.4, 1.6, radius) *
        (1.0 - smoothstep(2.6, 2.8, radius));

    vec3 inner =
        vec3(1.0, 0.9, 0.6);

    vec3 outer =
        vec3(1.0, 0.35, 0.05);

    vec3 color =
        mix(inner, outer,
            (radius - 1.4) / (2.8 - 1.4));
    float glow =
        1.0 +
        0.3 *
        sin(radius * 35.0);

    return color * ring * glow * 5.0;
}

void main()
{
    vec3 rayDirection = generatePrimaryRay();

    RayState ray =
        integrateRay(
            uCameraPosition,
            rayDirection
        );


    vec3 disk =
        sampleAccretionDisk(ray.position);

    if (length(disk) > 0.0)
    {
        FragColor = vec4(disk, 1.0);
    }
    else
    {
        FragColor =
            vec4(sampleEnvironment(ray.momentum), 1.0);
    }
    if (ray.captured)
    {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
}
