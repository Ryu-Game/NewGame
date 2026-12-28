
#include "DxLib.h"
#include "Menu.h"
#include "SceneMgr.h"
#include "Input.h"

/*******************************************
 * 初期化処理
 ******************************************/
void Menu_Initialize() {

}


/*******************************************
 * 終了処理
 ******************************************/
void Menu_Finalize() {

}


/*******************************************
 * 更新処理
 ******************************************/
void Menu_Update() {
    // SPACEキーが押されたらゲーム画面に切り替える
    if (KeyTrigger(KEY_INPUT_SPACE)) {
        SceneMgr_ChangeScene(eScene_Game);
    }
}


/*******************************************
 * 描画処理
 ******************************************/
void Menu_Draw() {
    // 文字サイズを設定
    SetFontSize(50);

    // ゲーム開始案内を表示
    DrawString(
        mgr.SCREEN_WIDTH / 2 - 120,
        mgr.SCREEN_HEIGHT / 2 - 50,
        "SPACEキー\nゲーム開始",
        0xffffff
    );
}
