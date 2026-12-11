#pragma once

class AssetManager;
class DirectXCommon;
class GPUParticlePipeline;
class Input;
class Object3dCommon;
class SpriteCommon;
class TextureManager;
class Time;

/// <summary>
/// シーンへ貸し出すエンジンサービスの非所有参照をひとまとめにする。
/// </summary>
struct SceneContext {
	// ゲームロジックとアセット取得
	AssetManager *assets = nullptr; // モデル、テクスチャ、音声を取得する統一窓口
	Input *input = nullptr;         // デバイス非依存の入力アクション
	Time *time = nullptr;           // フレーム時間とゲーム内時間

	// 2D・3D描画
	DirectXCommon *directXCommon = nullptr;   // DirectX 12描画基盤
	TextureManager *textureManager = nullptr; // 描画オブジェクトが参照するテクスチャ管理
	SpriteCommon *spriteCommon = nullptr;     // スプライト共通描画機能
	Object3dCommon *object3dCommon = nullptr; // 3Dオブジェクト共通描画機能

	// GPUパーティクル
	GPUParticlePipeline *gpuParticlePipeline = nullptr; // GPUパーティクル共通パイプラインへの非所有参照
};
