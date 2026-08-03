#version 460 core

out vec4 FragColor;

uniform vec3 uCameraPosition;
uniform vec3 uCameraForward;
uniform vec3 uCameraRight;
uniform vec3 uCameraUp;
uniform vec2 uResolution;
uniform float uVerticalFov;

uniform float uGravitationalConstant;
uniform float uGravityStrength;
uniform float uBlackHoleMass;
uniform float uStepSize;
uniform int uMaxSteps;

uniform vec3 uBlackHolePosition;
uniform float uEventHorizonRadius;
uniform float uInfluenceRadius;
uniform float uDiskInnerRadius;
uniform float uDiskOuterRadius;
uniform float uDiskHalfThickness;
uniform int uCollectStepStats;

layout(std430, binding = 0) buffer StepStatistics
{
    uint raySteps[];
};

const float PI = 3.14159265358979323846;

struct Ray
{
    vec3 origin;
    vec3 direction;
};

struct RayState
{
    vec3 position;
    vec3 direction;
    vec3 diskPosition;
    bool captured;
    bool escaped;
    bool hitDisk;
    int steps;
};

float hash(vec2 value)
{
    return fract(sin(dot(value, vec2(127.1, 311.7))) * 43758.5453123);
}

Ray generatePrimaryRay()
{
    vec2 ndc = gl_FragCoord.xy / uResolution;
    ndc = ndc * 2.0 - 1.0;

    float aspect = uResolution.x / uResolution.y;
    float scale = tan(radians(uVerticalFov) * 0.5);

    Ray ray;
    ray.origin = uCameraPosition;
    ray.direction = normalize(
        uCameraForward +
        ndc.x * aspect * scale * uCameraRight +
        ndc.y * scale * uCameraUp
    );
    return ray;
}

vec3 computeAcceleration(vec3 position)
{
    vec3 offset = position - uBlackHolePosition;
    float radius = max(length(offset), uEventHorizonRadius * 1.001);

    return
        -uGravityStrength *
        uGravitationalConstant *
        uBlackHoleMass *
        offset /
        (radius * radius * radius);
}

bool intersectAccretionDisk(vec3 previous, vec3 current, out vec3 hitPosition)
{
    float previousHeight = previous.y - uBlackHolePosition.y;
    float currentHeight = current.y - uBlackHolePosition.y;

    if ((previousHeight > uDiskHalfThickness && currentHeight > uDiskHalfThickness) ||
        (previousHeight < -uDiskHalfThickness && currentHeight < -uDiskHalfThickness))
    {
        return false;
    }

    float denominator = previousHeight - currentHeight;
    float hitT = 0.5;
    if (abs(denominator) > 0.00001)
    {
        hitT = clamp(previousHeight / denominator, 0.0, 1.0);
    }

    hitPosition = mix(previous, current, hitT);
    vec3 localPosition = hitPosition - uBlackHolePosition;
    float radius = length(localPosition.xz);
    return radius >= uDiskInnerRadius && radius <= uDiskOuterRadius;
}

RayState traceRay(Ray ray)
{
    RayState state;
    state.position = ray.origin;
    state.direction = ray.direction;
    state.diskPosition = vec3(0.0);
    state.captured = false;
    state.escaped = false;
    state.hitDisk = false;
    state.steps = 0;

    for (int i = 0; i < uMaxSteps; ++i)
    {
        float radius = length(state.position - uBlackHolePosition);
        if (radius <= uEventHorizonRadius)
        {
            state.captured = true;
            return state;
        }
        if (radius >= uInfluenceRadius)
        {
            state.escaped = true;
            return state;
        }

        vec3 previousPosition = state.position;
        vec3 k1Position = state.direction;
        vec3 k1Direction = computeAcceleration(state.position);

        vec3 midpointPosition =
            state.position + 0.5 * uStepSize * k1Position;
        vec3 midpointDirection = normalize(
            state.direction + 0.5 * uStepSize * k1Direction
        );

        vec3 k2Direction = computeAcceleration(midpointPosition);
        state.position += uStepSize * midpointDirection;
        state.direction = normalize(state.direction + uStepSize * k2Direction);
        state.steps = i + 1;

        radius = length(state.position - uBlackHolePosition);
        if (radius <= uEventHorizonRadius)
        {
            state.captured = true;
            return state;
        }

        if (intersectAccretionDisk(previousPosition, state.position, state.diskPosition))
        {
            state.hitDisk = true;
            return state;
        }

        if (radius >= uInfluenceRadius)
        {
            state.escaped = true;
            return state;
        }
    }

    state.escaped = true;
    return state;
}

vec3 sampleSky(vec3 direction)
{
    direction = normalize(direction);
    vec2 uv = vec2(
        atan(direction.z, direction.x) / (2.0 * PI) + 0.5,
        acos(clamp(direction.y, -1.0, 1.0)) / PI
    );

    float horizon = 1.0 - uv.y;
    vec3 sky = mix(
        vec3(0.001, 0.002, 0.008),
        vec3(0.012, 0.028, 0.07),
        horizon
    );

    vec2 starGrid = vec2(380.0, 190.0);
    vec2 starCell = floor(uv * starGrid);
    vec2 starLocal = fract(uv * starGrid) - 0.5;
    float starExists = step(0.985, hash(starCell));
    float starCore = 1.0 - smoothstep(0.045, 0.19, length(starLocal));
    float starTint = 0.75 + 0.25 * hash(starCell + 17.0);
    sky += starExists * starCore * vec3(1.0, 0.92, starTint) * 7.0;

    vec2 gridDistance = abs(fract(uv * vec2(18.0, 9.0)) - 0.5);
    float gridLine = smoothstep(0.48, 0.495, max(gridDistance.x, gridDistance.y));
    sky += gridLine * vec3(0.025, 0.05, 0.12);

    return sky;
}

vec3 shadeAccretionDisk(vec3 position)
{
    vec3 localPosition = position - uBlackHolePosition;
    float radius = length(localPosition.xz);
    float radialT = clamp(
        (radius - uDiskInnerRadius) / (uDiskOuterRadius - uDiskInnerRadius),
        0.0,
        1.0
    );

    float innerEdge = smoothstep(uDiskInnerRadius, uDiskInnerRadius + 0.12, radius);
    float outerEdge = 1.0 - smoothstep(uDiskOuterRadius - 0.18, uDiskOuterRadius, radius);
    float azimuth = atan(localPosition.z, localPosition.x);
    float turbulence = 0.78 + 0.22 * sin(radius * 28.0 - azimuth * 11.0);

    vec3 diskColor = mix(
        vec3(1.0, 0.9, 0.55),
        vec3(1.0, 0.06, 0.003),
        radialT
    );
    return diskColor * innerEdge * outerEdge * turbulence * 3.5;
}

void main()
{
    RayState ray = traceRay(generatePrimaryRay());

    if (uCollectStepStats != 0)
    {
        ivec2 pixel = ivec2(gl_FragCoord.xy);
        uint index = uint(pixel.y) * uint(uResolution.x) + uint(pixel.x);
        raySteps[index] = uint(ray.steps);
    }

    vec3 color;
    if (ray.captured)
    {
        color = vec3(0.0);
    }
    else if (ray.hitDisk)
    {
        color = shadeAccretionDisk(ray.diskPosition);
    }
    else
    {
        color = sampleSky(ray.direction);
    }

    color = color / (color + vec3(1.0));
    color = pow(color, vec3(1.0 / 2.2));
    FragColor = vec4(color, 1.0);
}
