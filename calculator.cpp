#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

#define PLUS 1
#define MINUS 2
#define MUTIPLY 3
#define DIVIDE 4

LRESULT CALLBACK WindowProcedure(HWND,UINT,WPARAM,LPARAM);

void AddControls(HWND);

HWND hNum1,hNum2;


int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow){
	WNDCLASSW wc = {0};

	wc.hbrBackground = CreateSolidBrush(RGB(60,60,60));
	wc.hCursor = LoadCursor(NULL,IDC_ARROW);
	wc.hInstance = hInst;
	wc.lpszClassName = L"Calculator";
	wc.lpfnWndProc = WindowProcedure;

	if (!RegisterClassW(&wc)){
		return -1;
	}

	CreateWindowW(L"Calculator", L"My Calculator",WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
		CW_USEDEFAULT,CW_USEDEFAULT,250,200,
		NULL,NULL,NULL,NULL);
	
	MSG msg = {0};
	
	while(GetMessage(&msg,NULL,NULL,NULL)){
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

LRESULT CALLBACK WindowProcedure(HWND hWnd,UINT msg,WPARAM wp,LPARAM lp){
	switch (msg){
		case WM_COMMAND:
            if (wp >= PLUS && wp <= DIVIDE){
                wchar_t num1[30],num2[30],res[100];

                GetWindowTextW(hNum1,num1,30);
                GetWindowTextW(hNum2,num2,30);

                double n1 = _wtof(num1);
                double n2 = _wtof(num2);
                double result = 0;

                if (wp == PLUS) result = n1 + n2;
                if (wp == MINUS) result = n1 - n2;
                if (wp == MUTIPLY) result = n1 * n2;
                if (wp == DIVIDE) result = n1 / n2;

                swprintf(res,100,L"%g", result);
                MessageBoxW(hWnd,res,L"Result",MB_OK);
            }
            break;
		case WM_CREATE:
			AddControls(hWnd);
			break;
		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProcW(hWnd,msg,wp,lp);
	}
	return 0;
}

void AddControls(HWND hWnd){

	CreateWindowW(L"Static",L"Please input two numbers",WS_VISIBLE | WS_CHILD | WS_BORDER,
        35,10,170,25,hWnd,NULL,NULL,NULL);
    hNum1 = CreateWindowW(L"Edit",L"",WS_VISIBLE | WS_CHILD | WS_BORDER,
        45,45,150,25,hWnd,NULL,NULL,NULL);
    hNum2 = CreateWindowW(L"Edit",L"",WS_VISIBLE | WS_CHILD | WS_BORDER,
        45,75,150,25,hWnd,NULL,NULL,NULL);

    CreateWindowW(L"Button",L"+",WS_VISIBLE | WS_CHILD,50,110,30,30,hWnd,(HMENU)PLUS,NULL,NULL);
    CreateWindowW(L"Button",L"-",WS_VISIBLE | WS_CHILD,85,110,30,30,hWnd,(HMENU)MINUS,NULL,NULL);
    CreateWindowW(L"Button",L"*",WS_VISIBLE | WS_CHILD,120,110,30,30,hWnd,(HMENU)MUTIPLY,NULL,NULL);
    CreateWindowW(L"Button",L"/",WS_VISIBLE | WS_CHILD,155,110,30,30,hWnd,(HMENU)DIVIDE,NULL,NULL);
}