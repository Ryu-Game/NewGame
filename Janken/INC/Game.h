
#pragma once

/*******************************************
 * ゲーム情報
 ******************************************/
struct Game {
    bool changeflg;     // 手の切り替え演出中かどうか
    int counttime;      // 演出用のカウント
    int judgenum;       // 勝敗の状態

    /****************
     * 変数名：judgenum
     * 0：ゲーム中
     * 1：勝利
     * 2：敗北
     * 3：あいこ
     ****************/

     // 画像情報
    int gh[3];          // グー・チョキ・パーの画像
    int jw;             // 画像の横幅
    int jh;             // 画像の縦幅
    double exRate;      // 画像の拡大率

    // 音声情報
    int soundgamestart; // ゲーム開始音
    int soundsame;      // あいこの音
    int soundhandle;    // 現在再生中の音声
};

// ゲーム情報
extern struct Game mg;


/*******************************************
 * ゲーム処理
 ******************************************/

 // 初期化処理
void Game_Initialize();

// 終了処理
void Game_Finalize();

// 更新処理
void Game_Update();

// 描画処理
void Game_Draw();

// 勝敗判定
void Game_Judge();

// 音声再生
void SoundPlayer(int handle);

// 音声終了判定
void SoundFinish();
