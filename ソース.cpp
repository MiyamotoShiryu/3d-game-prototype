#include "DxLib.h"
#include <stdio.h>
#include <iostream>
#include <Windows.h>
#include <math.h>




void create_ground() {
    int ModelHandle;
    float a, b;
    ModelHandle = MV1LoadModel("zimen.x");
    for (a = -10000; a < 10001; a = a + 100) {
        for (b = -10000; b < 10001; b = b + 100) {
            MV1SetPosition(ModelHandle, VGet(a, -100, b));
            MV1DrawModel(ModelHandle);
        }
    }
}

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd) {
    int Mouse = GetMouseInput(); // マウスの入力状態取得
    int Wheel = GetMouseWheelRotVol(); // ホイールの回転量取得
    float x, y, i, z;
    int ModelHandle, ModelHandle2, ModelHandle3;
    float a2, b2, c2;
    float a = 0.0f, b = 100.0f, c = 0.0f;
    float PI = 3.141592;
    float sita = PI / 2;
    float h_sita = 0;
    float height = 0;
    int x2, y2;
    POINT cursorPos;

    ChangeWindowMode(true);

    SetGraphMode(1920, 1120, 32);
    SetBackgroundColor(255, 255, 255);


    if (DxLib_Init() < 0) {
        // 初期化エラー ここはreturn -1;が入る
    }
    x = 100.0 * sin(sita);
    y = 100;
    z = 100.0 * cos(sita);

    //ここも関数に組み込みあり
    ModelHandle = MV1LoadModel("box.mv1");// ３Ｄモデルの読み込み
    ModelHandle2 = MV1LoadModel("box.mv1");
    ModelHandle3 = MV1LoadModel("box.mv1");


    SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x, y, z)); // カメラ初期位置設定

    SetMouseDispFlag(FALSE);
    //移動と視点切り替え制御関数
    while (ProcessMessage() == 0) {
        SetLightDirection(VGet(-x, 50, -z));
        GetCursorPos(&cursorPos);
        // マウスの座標取得
        GetMousePoint(&x2, &y2);
        if (cursorPos.x < 290) {
            // 左フリック
            sita = sita - PI / 180;
            x = 100.0 * sin(sita);
            z = 100.0 * cos(sita);
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (cursorPos.x > 310) {
            // 右フリック
            sita = sita + PI / 180;
            x = 100.0 * sin(sita);
            z = 100.0 * cos(sita);
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (cursorPos.y < 290) {
            //  上フリック
            if (h_sita < (75 * PI) / 180) {
                h_sita = h_sita + (PI / 180);
                y = 100 * tan(h_sita);
                SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
            }
        }
        if (cursorPos.y > 310) {
            // 下フリック
            if (h_sita > -((75 * PI) / 180)) {
                h_sita = h_sita - (PI / 180);
                y = 100 * tan(h_sita);
                SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
            }
        }


        //WASD制御
        if (GetKeyState('W') & 0x8000) {
            // 前進処理
            a = a + 10 * sin(sita);
            c = c + 10 * cos(sita);
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (GetKeyState('A') & 0x8000) {
            // 左移動
            a = a + 10 * sin(sita - (PI / 2));
            c = c + 10 * cos(sita - (PI / 2));
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (GetKeyState('S') & 0x8000) {
            // 後ろ移
            a = a - 10 * sin(sita);
            c = c - 10 * cos(sita);
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (GetKeyState('D') & 0x8000) {
            // 右移動
            a = a + 10 * sin(sita + (PI / 2));
            c = c + 10 * cos(sita + (PI / 2));
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (GetKeyState('G') & 0x8000) {
            // 上移動
            b = b + 10;
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }
        if (GetKeyState('H') & 0x8000) {
            // 下移動
            b = b - 10;
            SetCameraPositionAndTarget_UpVecY(VGet(a, b, c), VGet(x + a, y + b, z + c));
        }


        SetCursorPos(300, 300);
        // ここから創造と破壊後で関数化したい
        ClearDrawScreen();
        create_ground();
        MV1DrawModel(ModelHandle);
        MV1SetPosition(ModelHandle, VGet(500.0f, 250.0f, 0.0f));
        MV1DrawModel(ModelHandle2);
        MV1SetPosition(ModelHandle2, VGet(0.0f, 250.0f, 500.0f));
        MV1DrawModel(ModelHandle3);
        MV1SetPosition(ModelHandle3, VGet(-500.0f, 250.0f, 0.0f));
        ScreenFlip();

    }

    MV1DeleteModel(ModelHandle); // モデルハンドルの削除
    DxLib_End();

    return 0;
    }

    


    