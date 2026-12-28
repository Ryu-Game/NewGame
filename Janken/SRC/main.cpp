#include "DxLib.h"
#include "SceneMgr.h"

/*******************************************
 * メイン処理
 ******************************************/
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    // ウィンドウモードに変更
    ChangeWindowMode(TRUE);

    // 画面サイズを設定
    SetGraphMode(mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT, mgr.SCREEN_CHIP);

    // DxLibを初期化
    if (DxLib_Init() == -1) {
        return -1;
    }

    // 描画先を裏画面に設定
    SetDrawScreen(DX_SCREEN_BACK);

    // シーン管理を初期化
    SceneMgr_Initialize();


    // =====================================
    // ゲームループ
    // =====================================

    while (ProcessMessage() == 0) {

        // 画面をクリア
        ClearDrawScreen();

        // シーンの更新
        if (!SceneMgr_Update()) {
            break;
        }

        // シーンの描画
        SceneMgr_Draw();

        // 裏画面を表画面に反映
        ScreenFlip();
    }


    // =====================================
    // 終了処理
    // =====================================

    // シーン管理を終了
    SceneMgr_Finalize();

    // DxLibを終了
    DxLib_End();

    return 0;
}