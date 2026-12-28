
#pragma once

/*******************************************
 * シーン管理
 ******************************************/

 // シーンの種類
typedef enum {
    eScene_Menu,    // メニュー画面
    eScene_Game,    // ゲーム画面
    eScene_Config,  // 設定画面
    eScene_None     // シーンなし
} eScene;


// シーン管理情報
struct SceneMgr {
    const int SCREEN_WIDTH = 640;
    const int SCREEN_HEIGHT = 480;
    const int SCREEN_CHIP = 32;

    int BackImg;    // メニュー背景画像
};

// シーン管理情報
extern struct SceneMgr mgr;


/*******************************************
 * シーン管理処理
 ******************************************/

 // シーン管理の初期化
void SceneMgr_Initialize();

// シーン管理の終了
void SceneMgr_Finalize();

// シーンの更新
// 終了する場合はfalseを返す
bool SceneMgr_Update();

// シーンの描画
void SceneMgr_Draw();

// シーンを切り替える
void SceneMgr_ChangeScene(eScene nextScene);
