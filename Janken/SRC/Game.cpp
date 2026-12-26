#include "DxLib.h"
#include "Game.h"
#include "Input.h"
#include "SceneMgr.h"

// ゲーム情報・プレイヤー情報
struct Game mg;
struct Player mp;


/*******************************************
 * ゲーム初期化
 ******************************************/
void Game_Initialize() {

    // 【変更しない】
    // 画像の読み込み
    LoadDivGraph("images/janken.png", 3, 3, 1, mp.jw, mp.jh, mp.gh);

    // ゲームの初期状態を設定
    mg.changeflg = true;
    mg.counttime = rand();
    mg.judgenum = 0;

    // 音声ファイルの読み込み
    mg.soundgamestart = LoadSoundMem("sound/jankenpon.mp3");
    mg.soundsame = LoadSoundMem("sound/aikodesho.mp3");
    mg.soundhandle = -1;

    // ゲーム開始音を再生
    SoundPlayer(mg.soundgamestart);
}


/*******************************************
 * ゲーム終了
 ******************************************/
void Game_Finalize() {

    // 【重要】
    // ゲーム終了時に必要な処理を行う場所
}


/*******************************************
 * ゲーム更新
 ******************************************/
void Game_Update() {

    // 【変更しない】
    // 音声の再生終了を確認
    SoundFinish();

    // プレイヤーとコンピューターの手を処理
    PlayerHands();

    // 勝敗を判定
    Game_Judge();
}


/*******************************************
 * ゲーム描画
 ******************************************/
void Game_Draw() {

    // 【変更しない】
    // 画面の背景を描画
    SetFontSize(60);
    DrawBox(0, 0, mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT / 2, 0xff0000, 1);
    DrawBox(0, mgr.SCREEN_HEIGHT / 2, mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT, 0x0000ff, 1);

    // エネミー表示
    DrawRotaGraph(
        mgr.SCREEN_WIDTH / 2,
        mp.jh * mp.exRate - 50,
        mp.exRate, 0,
        mp.gh[mp.eHand], 1, 0
    );

    // プレイヤー表示
    DrawRotaGraph(
        mgr.SCREEN_WIDTH / 2,
        mp.jh + 30,
        mp.exRate, 0,
        mp.gh[mp.pHand], 1, 0
    );

    // 【重要】
    // 勝敗に応じて表示する文字を変更
    switch (mg.judgenum) {
    case 1:
        DrawString(30, mgr.SCREEN_HEIGHT - 120, "勝ち！", 0xffffff);
        break;

    case 2:
        DrawString(30, mgr.SCREEN_HEIGHT - 120, "負け…", 0xffffff);
        break;

    case 3:
        DrawString(mgr.SCREEN_WIDTH / 2, mgr.SCREEN_HEIGHT - 120, "あいこで・・・", 0xffffff);
        break;
    }
}


/*******************************************
 * プレイヤー・コンピューターの手の処理
 ******************************************/
void PlayerHands() {

    // =====================================
    // 【学習ポイント①】
    // コンピューターの手を決める
    // =====================================

    // 手を選んでいる間は、手の画像を切り替える
    if (mg.changeflg) {
        mp.eHand = ++mg.counttime / 5 % 3;
        mp.pHand = ++mg.counttime / 5 % 3;
    }

    // =====================================
    // 【重要】
    // 入力を受け付ける条件
    // =====================================

    // 手を選択できる状態で、音声が再生されていない場合
    if (mg.changeflg && mg.soundhandle == -1) {

        // =================================
        // 【学習ポイント②】
        // キーボード入力によって手を決める
        // 
        // 1：グー
        // 2：チョキ
        // 3：パー
        // =================================

        if (KeyTrigger(KEY_INPUT_1)) {
            mp.pHand = 0;
        }
        else if (KeyTrigger(KEY_INPUT_2)) {
            mp.pHand = 1;
        }
        else if (KeyTrigger(KEY_INPUT_3)) {
            mp.pHand = 2;
        }

        // 手の選択を終了
        if (
            KeyTrigger(KEY_INPUT_1) ||
            KeyTrigger(KEY_INPUT_2) ||
            KeyTrigger(KEY_INPUT_3)
            ) {
            mg.changeflg = false;
        }
    }
}


/*******************************************
 * 勝敗判定
 ******************************************/
void Game_Judge() {

    // 手の選択が終了している場合
    if (!mg.changeflg) {

        // まだ勝敗が決まっていない場合
        if (mg.judgenum == 0) {

            // =================================
            // 【学習ポイント③】
            // プレイヤーとコンピューターの手を比較して
            // 勝ち・負け・あいこを判定する
            // =================================

            int ehand_Judge = mp.eHand;

            if (ehand_Judge == 0) {
                ehand_Judge = 3;
            }

            // あいこ
            if (mp.pHand == mp.eHand) {
                mg.judgenum = 3;
            }

            // 勝ち
            else if (mp.pHand == ehand_Judge - 1) {
                mg.judgenum = 1;
            }

            // 負け
            else {
                mg.judgenum = 2;
            }
        }

        // =================================
        // 【重要】
        // SPACEキーを押したときの処理
        // =================================
        if (KeyTrigger(KEY_INPUT_SPACE)) {

            // あいこの場合は、もう一度じゃんけんをする
            if (mg.judgenum == 3) {
                mg.judgenum = 0;
                mg.changeflg = true;

                // あいこの音声を再生
                SoundPlayer(mg.soundsame);
            }

            // 勝ち・負けの場合はメニューに戻る
            else {
                SceneMgr_ChangeScene(eScene_Menu);
            }
        }
    }
}


/*******************************************
 * 音声再生
 ******************************************/
void SoundPlayer(int handle) {

    // 【変更しない】
    PlaySoundMem(handle, DX_PLAYTYPE_BACK);
    mg.soundhandle = handle;
}


/*******************************************
 * 音声終了判定
 ******************************************/
void SoundFinish() {

    // 【変更しない】
    if (mg.soundhandle != -1) {
        if (CheckSoundMem(mg.soundhandle) == 0) {
            mg.soundhandle = -1;
        }
    }
}