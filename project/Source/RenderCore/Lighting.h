#pragma once

#include "Graphics/Resource/MeshBuffer.h"
#include "Math/Vector.h"

namespace Tuna {
    struct PhongReflectionModel {
        Vector4 ambientColor;   
        Vector4 specularColor;  
        float ambientIntensity; 
        float specularIntensity;
        float shininess;        
        Vector3 cameraPosition; 
        float padding[2];       
    };

    inline constexpr int kMaxPointLights = 8;

    struct PointLight {
        Vector4 color;    
        Vector3 position; 
        float intensity;  
        float radius;     
        float decay;      
        float padding[2];
    };

    inline constexpr int kMaxSpotLights = 8;

    struct SpotLight {
        Vector4 color;
        Vector3 position;
        float intensity;

        Vector3 direction;
        float distance;

        float decay;
        float cosAngle;
        float cosFalloffStart;
        float padding;
    };

    struct DirectionalLight {
        Vector4 color;
        Vector3 direction;
        float intensity;

        int lightMode;
        int pointLightCount;
        int spotLightCount;

        float padding[5];

        PhongReflectionModel phong;
        PointLight pointLights[kMaxPointLights];
        SpotLight spotLights[kMaxSpotLights];
    };

    /// <summary>
    /// シーン全体で使用する平行光源を管理するクラス
    /// </summary>
    /// <remarks>
    /// ライト情報を更新し、GPUへ定数バッファとして転送する。
    /// ライティング方式の切り替えも担当する。
    /// </remarks>
    class Lighting {
    public:

        /// <summary>
        /// ライティング方式
        /// </summary>
        enum class LightingMode {
            None,
            Lambert,
            HalfLambert,
            Phong,
            BlinnPhong,
        };

    public:

        /// <summary>
        /// ライトを初期化する
        /// </summary>
        /// <param name="device">Direct3Dデバイス</param>
        void Initialize(ID3D12Device *device);

        /// <summary>
        /// ライト情報を更新する
        /// </summary>
        void Update();

        /// <summary>
        /// ライト情報をGPUへ設定する
        /// </summary>
        /// <param name="rootParameterIndex">RootParameter番号</param>
        /// <param name="commandList">描画コマンドリスト</param>
        void Bind(
            UINT rootParameterIndex,
            ID3D12GraphicsCommandList *commandList
        );

        /// <summary>
        /// ライティング方式を変更する
        /// </summary>
        /// <param name="mode">設定するライティング方式</param>
        void SetLightMode(LightingMode mode);

        /// <summary>
        /// ライト情報を取得する
        /// </summary>
        DirectionalLight *GetLightingData() { return lightingData_; }

        /// <summary>
        /// 現在のライティング方式を取得する
        /// </summary>
        LightingMode GetLightMode() const { return currentLightMode_; }

        // Phong反射の設定
        void SetAmbientColor(const Vector4 &color);
        void SetAmbientIntensity(float intensity);

        void SetSpecularColor(const Vector4 &color);
        void SetSpecularIntensity(float intensity);

        void SetShininess(float shininess);

        // カメラの位置
        void SetCameraPosition(const Vector3 &position);

        // ポイントライトの追加・削除
        void AddPointLight();
        void RemovePointLight(int index);

        // スポットライトの追加・削除
        void AddSpotLight();
        void RemoveSpotLight(int index);

    private:

        /// ライト用定数バッファ
        MeshBuffer constantBuffer_;

        /// CPU側から更新するライト情報
        DirectionalLight *lightingData_ = nullptr;

        /// 現在のライティング方式
        LightingMode currentLightMode_{};
    };
}