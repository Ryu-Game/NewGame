#include "DxLib.h"
#include "Game.h"
#include "Input.h"
#include "SceneMgr.h"

struct Game mg;
struct Player mp;

void Game_Initialize() {
	LoadDivGraph("images/janken.png", 3, 3, 1, mp.jw, mp.jh, mp.gh);
	mg.changeflg = true;
	mg.counttime = rand();
	mg.judgenum = 0;

	mg.soundgamestart = LoadSoundMem("sound/jankenpon.mp3");
	mg.soundsame = LoadSoundMem("sound/aikodesho.mp3");
	mg.soundhandle = -1;

	SoundPlayer(mg.soundgamestart);
}


void Game_Finalize() {
	
}


void Game_Update() {
	SoundFinish();

	PlayerHands();
	Game_Judge();
}


void Game_Draw() {
	SetFontSize(60);
	DrawBox(0, 0, mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT / 2, 0xff0000, 1);			//上半分赤を表示
	DrawBox(0, mgr.SCREEN_HEIGHT / 2, mgr.SCREEN_WIDTH, mgr.SCREEN_HEIGHT, 0x0000ff, 1);	//上半分青を表示

	//エネミー表示
	DrawRotaGraph(mgr.SCREEN_WIDTH / 2, mp.jh * mp.exRate - 50, mp.exRate, 0, mp.gh[mp.eHand], 1, 0);

	//Player表示
	DrawRotaGraph(mgr.SCREEN_WIDTH / 2, mp.jh+30, mp.exRate, 0, mp.gh[mp.pHand], 1, 0);

	//勝敗描画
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

void PlayerHands() {
	//ランダム描画処理
	if (mg.changeflg) {
		mp.eHand = ++mg.counttime / 5 % 3;
		mp.pHand = ++mg.counttime / 5 % 3;
	}

	//PlayerHand処理
	if (mg.changeflg && mg.soundhandle == -1) {
		if (KeyTrigger(KEY_INPUT_1) ||
			KeyTrigger(KEY_INPUT_2) ||
			KeyTrigger(KEY_INPUT_3)) {
			if (KeyTrigger(KEY_INPUT_1)) {
				mp.pHand = 0;
			}
			else if (KeyTrigger(KEY_INPUT_2)) {
				mp.pHand = 1;
			}
			else if (KeyTrigger(KEY_INPUT_3)) {
				mp.pHand = 2;
			}
			mg.changeflg = false;
		}
	}
}

void Game_Judge() {
	if (!mg.changeflg) {
		if (mg.judgenum == 0) {

			int ehand_Judge = mp.eHand;
			if (ehand_Judge == 0) {
				ehand_Judge = 3;
			}
			//あいこ
			if (mp.pHand == mp.eHand) {
				mg.judgenum = 3;
			}
			//勝ち
			else if (mp.pHand == ehand_Judge - 1) {
				mg.judgenum = 1;
			}
			//負け
			else {
				mg.judgenum = 2;
			}

		}
		if (KeyTrigger(KEY_INPUT_SPACE)) {
			if (mg.judgenum == 3) {
				mg.judgenum = 0;
				mg.changeflg = true;

				SoundPlayer(mg.soundsame);
			}
			else {
				SceneMgr_ChangeScene(eScene_Menu);
			}
		}
	}
}

//音源再処理
void SoundPlayer(int handle) {
	PlaySoundMem(handle, DX_PLAYTYPE_BACK);
	mg.soundhandle = handle;
}

//音源終了判定
void SoundFinish() {
	if (mg.soundhandle != -1) {
		if (CheckSoundMem(mg.soundhandle) == 0) {
			mg.soundhandle = -1;
		}
	}
}