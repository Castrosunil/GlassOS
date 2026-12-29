cbuffer GlassParams : register(b0)
{
    float2 targetSize;
    float2 surfaceCenter;
    float2 surfaceSize;
    float4 tint;
    float refraction;
    float edgeThickness;
    float blurRadius;
    float cornerRadius;
    float edgeLight;
    float opacity;
    float2 pointerOffset;
};

Texture2D desktopTexture : register(t0);
SamplerState linearClamp : register(s0);

struct VSOut
{
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
};

VSOut VSMain(uint vertexId : SV_VertexID)
{
    float2 p = float2((vertexId << 1) & 2, vertexId & 2);
    VSOut output;
    output.position = float4(p * 2.0 - 1.0, 0.0, 1.0);
    output.uv = p;
    return output;
}

float roundedBox(float2 point, float2 halfSize, float radius)
{
    float2 q = abs(point) - halfSize + radius;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - radius;
}

float surfaceMask(float2 pixel)
{
    float2 local = pixel - surfaceCenter;
    float2 halfSize = surfaceSize * 0.5;
    float distanceToShape = roundedBox(local, halfSize, min(cornerRadius, min(halfSize.x, halfSize.y)));
    return 1.0 - smoothstep(0.0, 1.5, distanceToShape);
}

float edgeMask(float2 pixel)
{
    float2 local = pixel - surfaceCenter;
    float2 halfSize = surfaceSize * 0.5;
    float outer = roundedBox(local, halfSize, cornerRadius);
    float inner = roundedBox(local, max(halfSize - edgeThickness, 0.0), max(cornerRadius - edgeThickness, 0.0));
    return saturate(smoothstep(0.0, 1.0, inner) - smoothstep(0.0, 1.0, outer));
}

float3 sampleBlurred(float2 uv, float2 texel)
{
    float3 color = 0.0;
    color += desktopTexture.SampleLevel(linearClamp, uv + texel * float2(-1.0, -1.0) * blurRadius, 0).rgb;
    color += desktopTexture.SampleLevel(linearClamp, uv + texel * float2( 1.0, -1.0) * blurRadius, 0).rgb;
    color += desktopTexture.SampleLevel(linearClamp, uv + texel * float2(-1.0,  1.0) * blurRadius, 0).rgb;
    color += desktopTexture.SampleLevel(linearClamp, uv + texel * float2( 1.0,  1.0) * blurRadius, 0).rgb;
    color += desktopTexture.SampleLevel(linearClamp, uv, 0).rgb * 2.0;
    return color / 6.0;
}

float4 PSMain(VSOut input) : SV_Target
{
    float2 pixel = input.uv * targetSize;
    float mask = surfaceMask(pixel);
    float edge = edgeMask(pixel);
    float2 centered = (pixel - surfaceCenter) / max(surfaceSize, 1.0);
    float2 normal = normalize(float2(centered.x, -centered.y) + float2(0.0001, 0.0001));
    float2 offset = normal * refraction * edgeThickness / targetSize;
    float3 background = sampleBlurred(input.uv + offset, 1.0 / targetSize);
    float3 lit = background + edge * edgeLight * float3(0.32, 0.58, 1.0);
    float3 result = lerp(lit, tint.rgb, tint.a * 0.42);
    return float4(result, mask * opacity);
}
