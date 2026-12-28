#include "DxLib.h"
#include "Game.h"
#include "Player.h"
#include "Enemy.h"
#include "Input.h"
#include "SceneMgr.h"


/*******************************************
 * ゲーム情報
 ******************************************/

 // ゲーム情報
struct Game mg;


/*******************************************
 * ゲーム初期化
 ******************************************/

void Game_Initialize() {

    // =====================================
    // 画像の設定
    // =====================================

    // 画像の大きさを設定
    mg.jw = 300;
    mg.jh = 360;

    // 画像の拡大率を設定
    mg.exRate = 0.5;

    // 画像ハンドルを初期化
    for (int i = 0; i < 3; i++) {
        mg.gh[i] = -1;
    }

    // グー・チョキ・パーの画像を読み込む
    LoadDivGraph(
        "images/janken.png",
        3, 3, 1,
        mg.jw, mg.jh,
        mg.gh
    );


    // =====================================
    // ゲームの初期状態を設定
    // =====================================

    // 手の切り替え演出を有効にする
    mg.changeflg = true;

    // 演出用のカウントを初期化
    mg.counttime = 0;

    // 勝敗を未決定にする
    mg.judgenum = 0;


    // =====================================
    // プレイヤー・コンピューターの初期化
    // =====================================

    Player_Initialize();
    Enemy_Initialize();


    // =====================================
    // 音声の読み込み
    // =====================================

    // 音声ハンドルを初期化
    mg.soundgamestart = -1;
    mg.soundsame = -1;
    mg.soundhandle = -1;

    // ゲーム開始音を読み込む
    mg.soundgamestart = LoadSoundMem("sound/jankenpon.mp3");

    // あいこの音を読み込む
    mg.soundsame = LoadSoundMem("sound/aikodesho.mp3");

    // ゲーム開始音を再生
    SoundPlayer(mg.soundgamestart);
}


/*******************************************
 * ゲーム終了
 ******************************************/

void Game_Finalize() {

    // =====================================
    // 画像の解放
    // =====================================

    // 読み込んだ画像を解放する
    for (int i = 0; i < 3; i++) {

        if (mg.gh[i] != -1) {
            DeleteGraph(mg.gh[i]);
            mg.gh[i] = -1;
        }
    }


    // =====================================
    // 音声の解放
    // =====================================

    // ゲーム開始音を解放
    if (mg.soundgamestart != -1) {
        DeleteSoundMem(mg.soundgamestart);
        mg.soundgamestart = -1;
    }

    // あいこの音を解放
    if (mg.soundsame != -1) {
        DeleteSoundMem(mg.soundsame);
        mg.soundsame = -1;
    }

    // 再生中の音声情報を初期化
    mg.soundhandle = -1;
}


/*******************************************
 * ゲーム更新
 ******************************************/

void Game_Update() {

    // =====================================
    // 音声の再生状態を確認
    // =====================================

    // 音声が終了しているか確認する
    SoundFinish();


    // =====================================
    // 手の切り替え演出
    // =====================================

    // まだ手を選択できる状態の場合
    if (mg.changeflg) {

        // 演出用のカウントを増やす
        mg.counttime++;

        // コンピューターの手を切り替える
        Enemy_Animation(mg.counttime);

        // プレイヤー側の表示も切り替える
        player.hand = enemy.hand;
    }


    // =====================================
    // プレイヤーの手を選択
    // =====================================

    // 音声が終了してから入力を受け付ける
    if (mg.changeflg && mg.soundhandle == -1) {

        // プレイヤーが手を選択したか確認
        if (Player_Update()) {

            // 手の切り替え演出を終了
            mg.changeflg = false;

            // コンピューターの手を乱数で決定
            Enemy_Select();
        }
    }


    // =====================================
    // 勝敗判定
    // =====================================

    Game_Judge();
}


/*******************************************
 * ゲーム描画
 ******************************************/

void Game_Draw() {

    // =====================================
    // 背景を描画
    // =====================================

    SetFontSize(60);

    // 上半分を赤色にする
    DrawBox(
        0, 0,
        mgr.SCREEN_WIDTH,
        mgr.SCREEN_HEIGHT / 2,
        0xff0000, 1
    );

    // 下半分を青色にする
    DrawBox(
        0, mgr.SCREEN_HEIGHT / 2,
        mgr.SCREEN_WIDTH,
        mgr.SCREEN_HEIGHT,
        0x0000ff, 1
    );


    // =====================================
    // コンピューターの手を描画
    // =====================================

    if (enemy.hand >= 0 && enemy.hand < 3 && mg.gh[enemy.hand] != -1) {

        DrawRotaGraph(
            mgr.SCREEN_WIDTH / 2,
            mg.jh * mg.exRate - 50,
            mg.exRate,
            0,
            mg.gh[enemy.hand],
            1, 0
        );
    }


    // =====================================
    // プレイヤーの手を描画
    // =====================================

    if (player.hand >= 0 && player.hand < 3 && mg.gh[player.hand] != -1) {

        DrawRotaGraph(
            mgr.SCREEN_WIDTH / 2,
            mg.jh + 30,
            mg.exRate,
            0,
            mg.gh[player.hand],
            1, 0
        );
    }


    // =====================================
    // 勝敗結果を表示
    // =====================================

    switch (mg.judgenum) {

        // 勝利
    case 1:
        DrawString(
            30,
            mgr.SCREEN_HEIGHT - 120,
            "勝ち！",
            0xffffff
        );
        break;

        // 敗北
    case 2:
        DrawString(
            30,
            mgr.SCREEN_HEIGHT - 120,
            "負け…",
            0xffffff
        );
        break;

        // あいこ
    case 3:
        DrawString(
            mgr.SCREEN_WIDTH / 2,
            mgr.SCREEN_HEIGHT - 120,
            "あいこで・・・",
            0xffffff
        );
        break;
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
            // プレイヤーとコンピューターの手を比較
            //
            // 0：グー
            // 1：チョキ
            // 2：パー
            // =================================

            // あいこの場合
            if (player.hand == enemy.hand) {
                mg.judgenum = 3;
            }

            // プレイヤーが勝つ場合
            else if (
                (player.hand == 0 && enemy.hand == 1) ||
                (player.hand == 1 && enemy.hand == 2) ||
                (player.hand == 2 && enemy.hand == 0)
                ) {
                mg.judgenum = 1;
            }

            // それ以外はプレイヤーの負け
            else {
                mg.judgenum = 2;
            }
        }


        // =================================
        // SPACEキーを押したときの処理
        // =================================

        if (KeyTrigger(KEY_INPUT_SPACE)) {

            // あいこの場合
            if (mg.judgenum == 3) {

                // 勝敗を初期状態に戻す
                mg.judgenum = 0;

                // 手の切り替え演出を再開
                mg.changeflg = true;

                // カウントを初期化
                mg.counttime = 0;

                // あいこの音声を再生
                SoundPlayer(mg.soundsame);
            }

            // 勝ち・負けの場合
            else {

                // メニュー画面に戻る
                SceneMgr_ChangeScene(eScene_Menu);
            }
        }
    }
}


/*******************************************
 * 音声再生
 ******************************************/

void SoundPlayer(int handle) {

    // 正しい音声データがある場合
    if (handle != -1) {

        // 音声を再生
        PlaySoundMem(handle, DX_PLAYTYPE_BACK);

        // 再生中の音声を記録
        mg.soundhandle = handle;
    }
}


/*******************************************
 * 音声終了判定
 ******************************************/

void SoundFinish() {

    // 音声が再生中の場合
    if (mg.soundhandle != -1) {

        // 音声が終了したか確認
        if (CheckSoundMem(mg.soundhandle) == 0) {

            // 再生中の音声情報を初期化
            mg.soundhandle = -1;
        }
    }
}