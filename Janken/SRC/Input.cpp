#include "DxLib.h"
#include "Input.h"

// 前フレームのキー情報
static char iOldKey[256];

// 現在のキー情報
static char iNowKey[256];

// 初期化
void KeyInput_Initialize()
{
    GetHitKeyStateAll(iOldKey);

    for (int i = 0; i < 256; i++)
    {
        iNowKey[i] = iOldKey[i];
    }
}

// キー入力更新
void KeyInput_Update()
{
    // 前フレームの情報を保存
    for (int i = 0; i < 256; i++)
    {
        iOldKey[i] = iNowKey[i];
    }

    // 現在のキー情報を取得
    GetHitKeyStateAll(iNowKey);
}

// 押した瞬間
bool KeyTrigger(int key)
{
    return iNowKey[key] == 1 && iOldKey[key] == 0;
}

// 押している間
bool KeyPress(int key)
{
    return iNowKey[key] == 1;
}

// 離した瞬間
bool KeyRelease(int key)
{
    return iNowKey[key] == 0 && iOldKey[key] == 1;
}
