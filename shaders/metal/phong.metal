#include <metal_stdlib>
#include <simd/simd.h>

using namespace metal;

// Vertex input structure
struct VertexIn {
    float3 position  [[attribute(0)]];
    float3 normal    [[attribute(1)]];
    float2 texCoord  [[attribute(2)]];
};

// Vertex output / fragment input structure
struct VertexOut {
    float4 position [[position]];
    float3 worldPos;
    float3 normal;
    float2 texCoord;
};

// Lighting constants structure
struct LightingConstants {
    float3 lightPos;
    float  padding1;  // For alignment
    float3 viewPos;
    float  padding2;  // For alignment
    float3 lightColor;
    float  padding3;  // For alignment
    float3 objectColor;
    float  specularStrength;
};

// Vertex shader function
vertex VertexOut vertex_main(
    VertexIn in [[stage_in]],
    constant matrix_float4x4& modelMatrix [[buffer(0)]],
    constant matrix_float4x4& viewMatrix [[buffer(1)]],
    constant matrix_float4x4& projectionMatrix [[buffer(2)]],
    constant matrix_float4x4& normalMatrix [[buffer(3)]]) {
    
    VertexOut out;
    
    // Transform position
    float4 pos = float4(in.position, 1.0);
    float4 worldPos = modelMatrix * pos;
    float4 viewPos = viewMatrix * worldPos;
    out.position = projectionMatrix * viewPos;
    
    // Pass through other attributes
    out.worldPos = worldPos.xyz;
    out.normal = normalize((normalMatrix * float4(in.normal, 0.0)).xyz);
    out.texCoord = in.texCoord;
    
    return out;
}

// Fragment shader function with Phong lighting
fragment float4 fragment_main(
    VertexOut in [[stage_in]],
    constant LightingConstants& lighting [[buffer(4)]]) {
    
    // Normalize the interpolated normal
    float3 norm = normalize(in.normal);
    float3 lightDir = normalize(lighting.lightPos - in.worldPos);
    float3 viewDir = normalize(lighting.viewPos - in.worldPos);
    float3 reflectDir = reflect(-lightDir, norm);
    
    // Diffuse shading
    float diff = max(dot(norm, lightDir), 0.0);
    float3 diffuse = diff * lighting.lightColor;
    
    // Specular shading
    float specular = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    float3 specularResult = lighting.specularStrength * specular * lighting.lightColor;
    
    // Ambient
    float3 ambient = 0.1 * lighting.lightColor;
    
    // Combine results
    float3 result = (ambient + diffuse + specularResult) * lighting.objectColor;
    
    return float4(result, 1.0);
}