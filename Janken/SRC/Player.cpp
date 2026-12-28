
#include "DxLib.h"
#include "Input.h"
#include "Player.h"

/*******************************************
 * プレイヤー情報
 ******************************************/

 // プレイヤー情報
struct Player player;


/*******************************************
 * プレイヤー初期化
 ******************************************/
void Player_Initialize() {
    // 最初の手をグーに設定
    player.hand = 0;
}


/*******************************************
 * プレイヤー更新
 ******************************************/
bool Player_Update() {

    // =====================================
    // キーボード入力によって手を決める
    //
    // 1：グー
    // 2：チョキ
    // 3：パー
    // =====================================

    // 1キー：グー
    if (KeyTrigger(KEY_INPUT_1)) {
        player.hand = 0;
        return true;
    }

    // 2キー：チョキ
    else if (KeyTrigger(KEY_INPUT_2)) {
        player.hand = 1;
        return true;
    }

    // 3キー：パー
    else if (KeyTrigger(KEY_INPUT_3)) {
        player.hand = 2;
        return true;
    }

    // まだ手が選択されていない
    return false;
}
