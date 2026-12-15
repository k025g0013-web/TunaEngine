#include "object3D.hlsli"
    
struct Material
{
    float32_t4 color;
    int32_t enableLighting;
    float32_t4x4 uvTransform;
};

struct PhongReflectionModel
{
    float32_t4 ambientColor;
    float32_t4 specularColor;

    float32_t ambientIntensity;
    float32_t specularIntensity;
    float32_t shininess;
    
    float32_t cameraPositionX;
    float32_t cameraPositionY;
    float32_t cameraPositionZ;
    
    float32_t2 padding;
};

static const int32_t kMaxPointLights = 8;
struct PointLight
{
    float32_t4 color;
    float32_t3 position;
    float32_t intensity;
    float32_t radius;
    float32_t decay;
    float32_t2 padding;
};

static const int32_t kMaxSpotLights = 8;
struct SpotLight
{
    float32_t4 color;
    float32_t3 position;
    float32_t intensity;

    float32_t3 direction;
    float32_t distance;

    float32_t decay;
    float32_t cosAngle;
    float32_t cosFalloffStart;
    float32_t padding;
};

struct DirectionalLight
{
    float32_t4 color;

    float32_t3 direction;
    float32_t intensity;

    int32_t lightMode;
    int32_t pointLightCount;
    int32_t spotLightCount;

    float32_t padding0;
    float32_t padding1;
    float32_t padding2;
    float32_t padding3;
    float32_t padding4;

    PhongReflectionModel phong;
    PointLight pointLights[kMaxPointLights];
    SpotLight spotLights[kMaxSpotLights];
};

ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float32_t4> gTexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);

struct PixelShaderOutput
{
    float32_t4 color : SV_TARGET0;
};

// 共通計算関数
//=========================
float32_t3 GetCameraPosition()
{
    return float32_t3(
        gDirectionalLight.phong.cameraPositionX,
        gDirectionalLight.phong.cameraPositionY,
        gDirectionalLight.phong.cameraPositionZ);
}

float32_t CalculateDiffuse(float32_t3 N, float32_t3 L, int32_t mode)
{
    float32_t NdotL = dot(N, L);

    // Half-Lambert
    if (mode == 2)
    {
        return pow(NdotL * 0.5f + 0.5f, 2.0f);
    }

    // Lambert / Phong / Blinn-Phong
    return saturate(NdotL);
}

float32_t CalculateSpecular(float32_t3 N, float32_t3 L, float32_t3 V, int32_t mode)
{
    float32_t NdotL = dot(N, L);

    // 裏面からの鏡面反射を防ぐ
    if (NdotL <= 0.0f)
    {
        return 0.0f;
    }

    float32_t specularFactor = 0.0f;

    // Phong
    if (mode == 3)
    {
        float32_t3 R = reflect(-L, N);
        specularFactor = saturate(dot(R, V));
    }
    // Blinn-Phong
    else if (mode == 4)
    {
        float32_t3 H = normalize(L + V);
        specularFactor = saturate(dot(N, H));
    }

    return pow(
        specularFactor,
        max(gDirectionalLight.phong.shininess, 0.0001f)
    );
}

// ライト計算関数
//=========================
float32_t3 CalculateDirectionalLight(float32_t3 baseColor, float32_t3 normal, float32_t3 worldPosition)
{
    int32_t mode = gDirectionalLight.lightMode;

    float32_t3 N = normalize(normal);
    float32_t3 L = normalize(-gDirectionalLight.direction);
    float32_t3 V = normalize(GetCameraPosition() - worldPosition);

    // 拡散反射
    float32_t diffuseFactor = CalculateDiffuse(N, L, mode);

    float32_t3 diffuse =
        baseColor *
        gDirectionalLight.color.rgb *
        diffuseFactor *
        gDirectionalLight.intensity;

    // Phong / Blinn-Phong以外は鏡面反射・環境光なし
    if (mode != 3 && mode != 4)
    {
        return diffuse;
    }

    // 環境光
    float32_t3 ambient =
        baseColor *
        gDirectionalLight.phong.ambientColor.rgb *
        gDirectionalLight.phong.ambientIntensity;

    // 鏡面反射
    float32_t specularFactor =
        CalculateSpecular(N, L, V, mode);

    float32_t3 specular =
        gDirectionalLight.phong.specularColor.rgb *
        gDirectionalLight.color.rgb *
        specularFactor *
        gDirectionalLight.phong.specularIntensity *
        gDirectionalLight.intensity;

    return ambient + diffuse + specular;
}

float32_t3 CalculateOnePointLight(PointLight light, float32_t3 baseColor, float32_t3 normal, float32_t3 worldPosition)
{
    int32_t mode = gDirectionalLight.lightMode;

    float32_t3 N = normalize(normal);

    float32_t3 toLight = light.position - worldPosition;
    float32_t distance = length(toLight);

    // 半径外、または不正な半径の場合は影響なし
    if (light.radius <= 0.0f || distance >= light.radius)
    {
        return float32_t3(0.0f, 0.0f, 0.0f);
    }

    float32_t3 L = toLight / max(distance, 0.0001f);

    float32_t3 V = normalize(
        GetCameraPosition() - worldPosition
    );

    // 拡散反射
    float32_t diffuseFactor = CalculateDiffuse(N, L, mode);

    float32_t3 diffuse = baseColor * diffuseFactor;

    // 鏡面反射
    float32_t3 specular = float32_t3(0.0f, 0.0f, 0.0f);

    if (mode == 3 || mode == 4)
    {
        float32_t specularFactor =
            CalculateSpecular(N, L, V, mode);

        specular =
            gDirectionalLight.phong.specularColor.rgb *
            specularFactor *
            gDirectionalLight.phong.specularIntensity;
    }

    // 距離減衰
    float32_t attenuation = pow(
        saturate(1.0f - distance / light.radius),
        max(light.decay, 0.0f)
    );

    return (diffuse + specular) *
        light.color.rgb *
        light.intensity *
        attenuation;
}

float32_t3 CalculatePointLight(float32_t3 baseColor, float32_t3 normal, float32_t3 worldPosition)
{
    float32_t3 result = float32_t3(0.0f, 0.0f, 0.0f);

    int32_t count = clamp(
        gDirectionalLight.pointLightCount,
        0,
        kMaxPointLights
    );

    for (int32_t i = 0; i < count; ++i)
    {
        result += CalculateOnePointLight(
            gDirectionalLight.pointLights[i],
            baseColor,
            normal,
            worldPosition
        );
    }

    return result;
}

float32_t3 CalculateOneSpotLight(
    SpotLight light,
    float32_t3 baseColor,
    float32_t3 normal,
    float32_t3 worldPosition)
{
    int32_t mode = gDirectionalLight.lightMode;

    float32_t3 N = normalize(normal);

    // ライトからピクセルへの方向
    float32_t3 fromLight = worldPosition - light.position;
    float32_t distanceToLight = length(fromLight);

    // 照射距離外、または不正な距離の場合は影響なし
    if (light.distance <= 0.0f ||
        distanceToLight >= light.distance)
    {
        return float32_t3(0.0f, 0.0f, 0.0f);
    }

    float32_t3 lightToPixel =
        fromLight / max(distanceToLight, 0.0001f);

    // スポットライトの照射方向
    float32_t3 spotDirection = normalize(light.direction);

    // コーン角度
    float32_t cosTheta = dot(lightToPixel, spotDirection);

    // Falloff
    float32_t falloffFactor = saturate(
        (cosTheta - light.cosAngle) /
        max(light.cosFalloffStart - light.cosAngle, 0.0001f)
    );

    // ピクセルからライトへの方向
    float32_t3 L = -lightToPixel;

    float32_t3 V = normalize(
        GetCameraPosition() - worldPosition
    );

    // 拡散反射
    float32_t diffuseFactor = CalculateDiffuse(N, L, mode);

    float32_t3 diffuse = baseColor * diffuseFactor;

    // 鏡面反射
    float32_t3 specular = float32_t3(0.0f, 0.0f, 0.0f);

    if (mode == 3 || mode == 4)
    {
        float32_t specularFactor =
            CalculateSpecular(N, L, V, mode);

        specular =
            gDirectionalLight.phong.specularColor.rgb *
            specularFactor *
            gDirectionalLight.phong.specularIntensity;
    }

    // 距離減衰
    float32_t distanceAttenuation = pow(
        saturate(1.0f - distanceToLight / light.distance),
        max(light.decay, 0.0f)
    );

    // 最終的なライティング
    return (diffuse + specular) *
        light.color.rgb *
        light.intensity *
        distanceAttenuation *
        falloffFactor;
}

float32_t3 CalculateSpotLight(float32_t3 baseColor, float32_t3 normal, float32_t3 worldPosition)
{
    float32_t3 result = float32_t3(0.0f, 0.0f, 0.0f);

    int32_t count = clamp(
        gDirectionalLight.spotLightCount,
        0,
        kMaxSpotLights
    );

    for (int32_t i = 0; i < count; ++i)
    {
        result += CalculateOneSpotLight(
            gDirectionalLight.spotLights[i],
            baseColor,
            normal,
            worldPosition
        );
    }

    return result;
}

// main
//=========================
PixelShaderOutput main(VertexShaderOutput input)
{
    PixelShaderOutput output;

    // UV変換
    float32_t4 transformedUV = mul(
        float32_t4(input.texcoord, 0.0f, 1.0f),
        gMaterial.uvTransform
    );

    // テクスチャ取得
    float32_t4 textureColor =
        gTexture.Sample(gSampler, transformedUV.xy);

    // 2値抜き
    if (textureColor.a < 0.5f)
    {
        discard;
    }

    float32_t4 baseColor = gMaterial.color * textureColor;

    // ライティングなし
    if (gMaterial.enableLighting == 0 ||
        gDirectionalLight.lightMode == 0)
    {
        output.color = baseColor;
        return output;
    }

    // DirectionalLight
    float32_t3 finalColor = CalculateDirectionalLight(
        baseColor.rgb,
        input.normal,
        input.worldPosition
    );

    // PointLight
    finalColor += CalculatePointLight(
        baseColor.rgb,
        input.normal,
        input.worldPosition
    );
    
    // SpotLight
    finalColor += CalculateSpotLight(
        baseColor.rgb,
        input.normal,
        input.worldPosition
    );

    output.color = float32_t4(finalColor, baseColor.a);

    return output;
}