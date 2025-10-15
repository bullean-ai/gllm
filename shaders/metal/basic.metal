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

// Vertex shader function
vertex VertexOut vertex_main(VertexIn in [[stage_in]],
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
    out.normal = (normalMatrix * float4(in.normal, 0.0)).xyz;
    out.texCoord = in.texCoord;
    
    return out;
}

// Fragment shader function
fragment float4 fragment_main(VertexOut in [[stage_in]],
                             constant float3& lightPos [[buffer(4)]],
                             constant float3& viewPos [[buffer(5)]],
                             constant float3& lightColor [[buffer(6)]],
                             constant float3& objectColor [[buffer(7)]]) {
    
    // Basic lighting calculation
    float3 norm = normalize(in.normal);
    float3 lightDir = normalize(lightPos - in.worldPos);
    
    // Diffuse shading
    float diff = max(dot(norm, lightDir), 0.0);
    float3 diffuse = diff * lightColor;
    
    // Ambient
    float3 ambient = 0.1 * lightColor;
    
    // Combine results
    float3 result = (ambient + diffuse) * objectColor;
    
    return float4(result, 1.0);
}