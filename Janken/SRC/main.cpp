#include "DxLib.h"
#include "SceneMgr.h"
#include "Input.h"

/*******************************************
 * メイン処理
 ******************************************/
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    // ウィンドウモードに変更
    ChangeWindowMode(TRUE);

    // 画面サイズを設定
    SetGraphMode(mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT, mgr.SCREEN_CHIP);

    // 描画先を裏画面に設定
    SetDrawScreen(DX_SCREEN_BACK);

    // DxLibを初期化
    if (DxLib_Init() == -1) {
        return -1;
    }

    // 初期シーンを設定
    SceneMgr_Initialize();

    // ゲームループ

    while (ProcessMessage() == 0) {

        ClearDrawScreen();

        // シーンの更新
        if (!SceneMgr_Update()) {
            break;
        }

        // シーンの描画
        SceneMgr_Draw();

        ScreenFlip();
    }

    // シーン管理の終了処理
    SceneMgr_Finalize();

    // DxLibの終了
    DxLib_End();


    return 0;
}
