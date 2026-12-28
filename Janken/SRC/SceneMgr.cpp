#include "DxLib.h"
#include "SceneMgr.h"
#include "Game.h"
#include "Menu.h"
#include "Input.h"


/*******************************************
 * シーン管理情報
 ******************************************/

 // シーン管理情報
struct SceneMgr mgr;

// 現在のシーン
static eScene mScene = eScene_Menu;

// 次に切り替えるシーン
static eScene mNextScene = eScene_None;


/*******************************************
 * 内部関数
 ******************************************/

 // シーンごとの初期化
static void SceneMgr_InitializeModule(eScene scene);

// シーンごとの終了処理
static void SceneMgr_FinalizeModule(eScene scene);


/*******************************************
 * シーン管理初期化
 ******************************************/

void SceneMgr_Initialize() {

    // 背景画像を初期化
    mgr.BackImg = -1;

    // キー入力情報を初期化
    KeyInput_Initialize();

    // 最初のシーンをメニューに設定
    mScene = eScene_Menu;
    mNextScene = eScene_None;

    // メニュー画面を初期化
    SceneMgr_InitializeModule(mScene);
}


/*******************************************
 * シーン管理終了
 ******************************************/

void SceneMgr_Finalize() {

    // 現在のシーンを終了
    SceneMgr_FinalizeModule(mScene);

    // 背景画像を削除
    if (mgr.BackImg != -1) {
        DeleteGraph(mgr.BackImg);
        mgr.BackImg = -1;
    }
}


/*******************************************
 * シーン更新
 ******************************************/

bool SceneMgr_Update() {

    // キー入力情報を更新
    KeyInput_Update();

    // ESCキーでゲームを終了
    if (KeyTrigger(KEY_INPUT_ESCAPE)) {
        return false;
    }

    // シーン切り替えが予約されている場合
    if (mNextScene != eScene_None) {

        // 現在のシーンを終了
        SceneMgr_FinalizeModule(mScene);

        // 次のシーンに切り替える
        mScene = mNextScene;
        mNextScene = eScene_None;

        // 新しいシーンを初期化
        SceneMgr_InitializeModule(mScene);
    }


    // =====================================
    // 現在のシーンを更新
    // =====================================

    switch (mScene) {

    case eScene_Menu:
        Menu_Update();
        break;

    case eScene_Game:
        Game_Update();
        break;
    }

    return true;
}


/*******************************************
 * シーン描画
 ******************************************/

void SceneMgr_Draw() {

    // メニュー画面の場合だけ背景画像を描画
    if (mScene == eScene_Menu && mgr.BackImg != -1) {
        DrawGraph(0, 0, mgr.BackImg, false);
    }


    // =====================================
    // 現在のシーンを描画
    // =====================================

    switch (mScene) {

    case eScene_Menu:
        Menu_Draw();
        break;

    case eScene_Game:
        Game_Draw();
        break;
    }
}


/*******************************************
 * シーン切り替え
 ******************************************/

void SceneMgr_ChangeScene(eScene nextScene) {

    // 次に表示するシーンを予約
    mNextScene = nextScene;
}


/*******************************************
 * シーンごとの初期化
 ******************************************/

static void SceneMgr_InitializeModule(eScene scene) {

    switch (scene) {

    case eScene_Menu:

        // 背景画像を読み込む
        if (mgr.BackImg == -1) {
            mgr.BackImg = LoadGraph("images/MenuBack.png");
        }
        break;

    case eScene_Game:

        // ゲーム画面を初期化
        Game_Initialize();
        break;
    }
}


/*******************************************
 * シーンごとの終了処理
 ******************************************/

static void SceneMgr_FinalizeModule(eScene scene) {

    switch (scene) {

    case eScene_Game:

        // ゲーム画面を終了
        Game_Finalize();
        break;
    }
}