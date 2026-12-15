#include "Lighting.h"

#include "Math/VectorFunctions.h"

#include <numbers>
#include <cmath>

namespace Tuna {
    void Lighting::Initialize(ID3D12Device *device) {
        constantBuffer_.InitializeAsConstant(device, sizeof(DirectionalLight));

        lightingData_ = static_cast<DirectionalLight *>(constantBuffer_.Map());
        *lightingData_ = DirectionalLight{};

        // Phong反射
        lightingData_->phong.ambientColor = { 1.0f, 1.0f, 1.0f, 1.0f };
        lightingData_->phong.specularColor = { 1.0f, 1.0f, 1.0f, 1.0f };
        lightingData_->phong.ambientIntensity = 0.1f;
        lightingData_->phong.specularIntensity = 0.5f;
        lightingData_->phong.shininess = 32.0f;
        lightingData_->phong.cameraPosition = {};

        // 平行光源
        lightingData_->color = { 1.0f, 1.0f, 1.0f, 1.0f };
        lightingData_->direction = { 0.0f, -1.0f, 0.0f };
        lightingData_->intensity = 1.0f;

        SetLightMode(LightingMode::HalfLambert);
        AddPointLight();
    }

    void Lighting::Update() {

        // ライティング計算が正しく行えるよう光の方向を正規化する
        lightingData_->direction = Math::Normalize(lightingData_->direction);

        for (int i = 0; i < lightingData_->spotLightCount; ++i) {
            lightingData_->spotLights[i].direction =
                Math::Normalize(lightingData_->spotLights[i].direction);
        }
    }

    void Lighting::Bind(
        UINT rootParameterIndex,
        ID3D12GraphicsCommandList *commandList
    ) {
        // ライト用定数バッファをシェーダへ設定する
        commandList->SetGraphicsRootConstantBufferView(
            rootParameterIndex,
            constantBuffer_.GetGPUVirtualAddress()
        );
    }

    void Lighting::SetLightMode(LightingMode mode) {

        // ライト情報が生成済みの場合のみ設定を反映する
        if (lightingData_) {
            currentLightMode_ = mode;
            lightingData_->lightMode = static_cast<int>(mode);
        }
    }

    void Lighting::SetAmbientColor(const Vector4 &color) {
        lightingData_->phong.ambientColor = color;
    }

    void Lighting::SetAmbientIntensity(float intensity) {
        lightingData_->phong.ambientIntensity =
            (std::max)(0.0f, intensity);
    }

    void Lighting::SetSpecularColor(const Vector4 &color) {
        lightingData_->phong.specularColor = color;
    }

    void Lighting::SetSpecularIntensity(float intensity) {
        lightingData_->phong.specularIntensity =
            (std::max)(0.0f, intensity);
    }

    void Lighting::SetShininess(float shininess) {
        lightingData_->phong.shininess =
            (std::max)(1.0f, shininess);
    }

    void Lighting::SetCameraPosition(const Vector3 &position) {
        lightingData_->phong.cameraPosition = position;
    }

    void Lighting::AddPointLight() {
        int &count = lightingData_->pointLightCount;
        if (count >= kMaxPointLights) {
            return;
        }

        PointLight &light = lightingData_->pointLights[count];
        light = PointLight{};
        light.color = { 1.0f, 1.0f, 1.0f, 1.0f };
        light.position = { 1.5f - count * 1.0f, 1.5f, -1.5f };
        light.intensity = 1.0f;
        light.radius = 5.0f;
        light.decay = 1.0f;
        ++count;
    }

    void Lighting::RemovePointLight(int index) {
        int &count = lightingData_->pointLightCount;
        if (index < 0 || index >= count) {
            return;
        }

        // 後ろの要素を前に詰める
        for (int i = index; i < count - 1; ++i) {
            lightingData_->pointLights[i] = lightingData_->pointLights[i + 1];
        }
        --count;
    }

    void Lighting::AddSpotLight() {
        int &count = lightingData_->spotLightCount;

        if (count >= kMaxSpotLights) {
            return;
        }

        SpotLight &light = lightingData_->spotLights[count];

        light = SpotLight{};

        light.color = { 1.0f, 1.0f, 1.0f, 1.0f };
        light.position = { 0.0f, 2.0f, 0.0f };
        light.intensity = 1.0f;

        light.direction = { 0.0f, -1.0f, 0.0f };
        light.distance = 10.0f;

        light.decay = 1.0f;
        light.cosAngle =
            std::cos(45.0f * std::numbers::pi_v<float> / 180.0f);

        light.cosFalloffStart =
            std::cos(25.0f * std::numbers::pi_v<float> / 180.0f);

        ++count;
    }

    void Lighting::RemoveSpotLight(int index) {
        int &count = lightingData_->spotLightCount;

        if (index < 0 || index >= count) {
            return;
        }

        for (int i = index; i < count - 1; ++i) {
            lightingData_->spotLights[i] =
                lightingData_->spotLights[i + 1];
        }

        --count;
    }
}