#include "stdafx.h"

#include <RefPosDlg.h>
#include "../../AdditiveIK/SetDlgPos.h"

#include <ChaScene.h>
#include <Model.h>
#include <Bone.h>
#include <OrgWindow.h>
#include <GlobalVar.h>


#define DBGH
#include <dbg.h>
#include <crtdbg.h>
#include <algorithm>


using namespace std;
using namespace OrgWinGUI;


extern HWND g_mainhwnd;//アプリケーションウインドウハンドル
extern ChaScene* g_chascene;


/////////////////////////////////////////////////////////////////////////////
// CRefPosDlg

CRefPosDlg::CRefPosDlg()
{
	InitParams();
}

CRefPosDlg::~CRefPosDlg()
{
	DestroyObjs();
}
	
int CRefPosDlg::DestroyObjs()
{
	if (m_dlgWnd) {
		m_dlgWnd->setVisible(false);
		m_dlgWnd->setListenMouse(false);
	}

	if (m_refposnumLabel) {
		delete m_refposnumLabel;
		m_refposnumLabel = nullptr;
	}
	if (m_refposnumSlider) {
		delete m_refposnumSlider;
		m_refposnumSlider = nullptr;
	}
	if (m_refposnumsp) {
		delete m_refposnumsp;
		m_refposnumsp = nullptr;
	}



	if (m_diffuseLabel) {
		delete m_diffuseLabel;
		m_diffuseLabel = nullptr;
	}
	if (m_diffuseRLabel) {
		delete m_diffuseRLabel;
		m_diffuseRLabel = nullptr;
	}
	if (m_diffuseRSlider) {
		delete m_diffuseRSlider;
		m_diffuseRSlider = nullptr;
	}
	if (m_diffuseRsp) {
		delete m_diffuseRsp;
		m_diffuseRsp = nullptr;
	}
	if (m_diffuseGLabel) {
		delete m_diffuseGLabel;
		m_diffuseGLabel = nullptr;
	}
	if (m_diffuseGSlider) {
		delete m_diffuseGSlider;
		m_diffuseGSlider = nullptr;
	}
	if (m_diffuseGsp) {
		delete m_diffuseGsp;
		m_diffuseGsp = nullptr;
	}
	if (m_diffuseBLabel) {
		delete m_diffuseBLabel;
		m_diffuseBLabel = nullptr;
	}
	if (m_diffuseBSlider) {
		delete m_diffuseBSlider;
		m_diffuseBSlider = nullptr;
	}
	if (m_diffuseBsp) {
		delete m_diffuseBsp;
		m_diffuseBsp = nullptr;
	}
	if (m_diffuseALabel) {
		delete m_diffuseALabel;
		m_diffuseALabel = nullptr;
	}
	if (m_diffuseASlider) {
		delete m_diffuseASlider;
		m_diffuseASlider = nullptr;
	}
	if (m_diffuseAsp) {
		delete m_diffuseAsp;
		m_diffuseAsp = nullptr;
	}



	if (m_current_diffuseLabel) {
		delete m_current_diffuseLabel;
		m_current_diffuseLabel = nullptr;
	}
	if (m_current_diffuseRLabel) {
		delete m_current_diffuseRLabel;
		m_current_diffuseRLabel = nullptr;
	}
	if (m_current_diffuseRSlider) {
		delete m_current_diffuseRSlider;
		m_current_diffuseRSlider = nullptr;
	}
	if (m_current_diffuseRsp) {
		delete m_current_diffuseRsp;
		m_current_diffuseRsp = nullptr;
	}
	if (m_current_diffuseGLabel) {
		delete m_current_diffuseGLabel;
		m_current_diffuseGLabel = nullptr;
	}
	if (m_current_diffuseGSlider) {
		delete m_current_diffuseGSlider;
		m_current_diffuseGSlider = nullptr;
	}
	if (m_current_diffuseGsp) {
		delete m_current_diffuseGsp;
		m_current_diffuseGsp = nullptr;
	}
	if (m_current_diffuseBLabel) {
		delete m_current_diffuseBLabel;
		m_current_diffuseBLabel = nullptr;
	}
	if (m_current_diffuseBSlider) {
		delete m_current_diffuseBSlider;
		m_current_diffuseBSlider = nullptr;
	}
	if (m_current_diffuseBsp) {
		delete m_current_diffuseBsp;
		m_current_diffuseBsp = nullptr;
	}
	if (m_current_diffuseALabel) {
		delete m_current_diffuseALabel;
		m_current_diffuseALabel = nullptr;
	}
	if (m_current_diffuseASlider) {
		delete m_current_diffuseASlider;
		m_current_diffuseASlider = nullptr;
	}
	if (m_current_diffuseAsp) {
		delete m_current_diffuseAsp;
		m_current_diffuseAsp = nullptr;
	}


	if (m_rainbowLabel) {
		delete m_rainbowLabel;
		m_rainbowLabel = nullptr;
	}
	if (m_rainbowcheck) {
		delete m_rainbowcheck;
		m_rainbowcheck = nullptr;
	}
	if (m_rainbowsp) {
		delete m_rainbowsp;
		m_rainbowsp = nullptr;
	}

	if (m_rainbowinvLabel) {
		delete m_rainbowinvLabel;
		m_rainbowinvLabel = nullptr;
	}
	if (m_rainbowinvcheck) {
		delete m_rainbowinvcheck;
		m_rainbowinvcheck = nullptr;
	}
	if (m_rainbowinvsp) {
		delete m_rainbowinvsp;
		m_rainbowinvsp = nullptr;
	}

	if (m_rainbowtimeLabel) {
		delete m_rainbowtimeLabel;
		m_rainbowtimeLabel = nullptr;
	}
	if (m_rainbowtimecheck) {
		delete m_rainbowtimecheck;
		m_rainbowtimecheck = nullptr;
	}
	if (m_rainbowtimesp) {
		delete m_rainbowtimesp;
		m_rainbowtimesp = nullptr;
	}

	if (m_linecheck) {
		delete m_linecheck;
		m_linecheck = nullptr;
	}

	if (m_monoLabel) {
		delete m_monoLabel;
		m_monoLabel = nullptr;
	}
	if (m_monocheck) {
		delete m_monocheck;
		m_monocheck = nullptr;
	}
	if (m_monosp) {
		delete m_monosp;
		m_monosp = nullptr;
	}

	if (m_parallaxeffectLabel) {
		delete m_parallaxeffectLabel;
		m_parallaxeffectLabel = nullptr;
	}
	if (m_parallaxeffectcheck) {
		delete m_parallaxeffectcheck;
		m_parallaxeffectcheck = nullptr;
	}
	if (m_parallaxeffectsp) {
		delete m_parallaxeffectsp;
		m_parallaxeffectsp = nullptr;
	}

	if (m_skipLabel) {
		delete m_skipLabel;
		m_skipLabel = nullptr;
	}
	if (m_skipcheck) {
		delete m_skipcheck;
		m_skipcheck = nullptr;
	}
	if (m_skipsp) {
		delete m_skipsp;
		m_skipsp = nullptr;
	}

	if (m_intervalLabel) {
		delete m_intervalLabel;
		m_intervalLabel = nullptr;
	}
	if (m_intervalSlider) {
		delete m_intervalSlider;
		m_intervalSlider = nullptr;
	}
	if (m_intervalsp) {
		delete m_intervalsp;
		m_intervalsp = nullptr;
	}

	if (m_solidcheck) {
		delete m_solidcheck;
		m_solidcheck = nullptr;
	}
	if (m_linecheck) {
		delete m_linecheck;
		m_linecheck = nullptr;
	}
	if (m_pointcheck) {
		delete m_pointcheck;
		m_pointcheck = nullptr;
	}
	if (m_pointsizesp) {
		delete m_pointsizesp;
		m_pointsizesp = nullptr;
	}
	if (m_pointsizeLabel) {
		delete m_pointsizeLabel;
		m_pointsizeLabel = nullptr;
	}
	if (m_pointsizeSlider) {
		delete m_pointsizeSlider;
		m_pointsizeSlider = nullptr;
	}

	if (m_powsp) {
		delete m_powsp;
		m_powsp = nullptr;
	}
	if (m_powLabel) {
		delete m_powLabel;
		m_powLabel = nullptr;
	}
	if (m_powSlider) {
		delete m_powSlider;
		m_powSlider = nullptr;
	}
	if (m_decsp) {
		delete m_decsp;
		m_decsp = nullptr;
	}
	if (m_decLabel) {
		delete m_decLabel;
		m_decLabel = nullptr;
	}
	if (m_decSlider) {
		delete m_decSlider;
		m_decSlider = nullptr;
	}

	if (m_texkindCombo) {
		delete m_texkindCombo;
		m_texkindCombo = nullptr;
	}



	if (m_linecheck) {
		delete m_linecheck;
		m_linecheck = nullptr;
	}


	if (m_targetcheck) {
		delete m_targetcheck;
		m_targetcheck = nullptr;
	}
	if (m_targetModelCombo) {
		delete m_targetModelCombo;
		m_targetModelCombo = nullptr;
	}
	if (m_targetBoneCombo) {
		delete m_targetBoneCombo;
		m_targetBoneCombo = nullptr;
	}
	if (m_targetsp1) {
		delete m_targetsp1;
		m_targetsp1 = nullptr;
	}
	if (m_targetsp2) {
		delete m_targetsp2;
		m_targetsp2 = nullptr;
	}


	if (m_nameLabel) {
		delete m_nameLabel;
		m_nameLabel = nullptr;
	}
	if (m_space01Label) {
		delete m_space01Label;
		m_space01Label = nullptr;
	}
	if (m_space02Label) {
		delete m_space02Label;
		m_space02Label = nullptr;
	}
	if (m_space03Label) {
		delete m_space03Label;
		m_space03Label = nullptr;
	}
	if (m_space04Label) {
		delete m_space04Label;
		m_space04Label = nullptr;
	}
	if (m_space05Label) {
		delete m_space05Label;
		m_space05Label = nullptr;
	}
	if (m_space06Label) {
		delete m_space06Label;
		m_space06Label = nullptr;
	}
	if (m_space07Label) {
		delete m_space07Label;
		m_space07Label = nullptr;
	}

	if (m_dlgWnd) {
		delete m_dlgWnd;
		m_dlgWnd = nullptr;
	}


	return 0;
}

void CRefPosDlg::InitParams()
{
	m_createdflag = false;
	m_visible = false;
	m_dlgWnd = nullptr;

	//m_PrepairUndo = nullptr;
	//m_UpdateAfterEditAngleLimit = nullptr;

	m_posx = 0;
	m_posy = 0;
	m_sizex = 150;
	m_sizey = 150;

	m_model = nullptr;
	m_refposnum = 1;
	m_diffuserate = ChaVector4(1.0f, 1.0f, 1.0f, 1.0f);
	m_rainbowmode = false;
	m_linedisp = false;

	m_dlgWnd = nullptr;

	m_refposnumsp = nullptr;
	m_refposnumLabel = nullptr;
	m_refposnumSlider = nullptr;

	m_diffuseLabel = nullptr;
	m_diffuseRsp = nullptr;
	m_diffuseRLabel = nullptr;
	m_diffuseRSlider = nullptr;
	m_diffuseGsp = nullptr;
	m_diffuseGLabel = nullptr;
	m_diffuseGSlider = nullptr;
	m_diffuseBsp = nullptr;
	m_diffuseBLabel = nullptr;
	m_diffuseBSlider = nullptr;
	m_diffuseAsp = nullptr;
	m_diffuseALabel = nullptr;
	m_diffuseASlider = nullptr;

	m_current_diffuseLabel = nullptr;
	m_current_diffuseRsp = nullptr;
	m_current_diffuseRLabel = nullptr;
	m_current_diffuseRSlider = nullptr;
	m_current_diffuseGsp = nullptr;
	m_current_diffuseGLabel = nullptr;
	m_current_diffuseGSlider = nullptr;
	m_current_diffuseBsp = nullptr;
	m_current_diffuseBLabel = nullptr;
	m_current_diffuseBSlider = nullptr;
	m_current_diffuseAsp = nullptr;
	m_current_diffuseALabel = nullptr;
	m_current_diffuseASlider = nullptr;



	m_rainbowsp = nullptr;
	m_rainbowLabel = nullptr;
	m_rainbowcheck = nullptr;

	m_rainbowinvsp = nullptr;
	m_rainbowinvLabel = nullptr;
	m_rainbowinvcheck = nullptr;

	m_rainbowtimesp = nullptr;
	m_rainbowtimeLabel = nullptr;
	m_rainbowtimecheck = nullptr;

	m_monosp = nullptr;
	m_monoLabel = nullptr;
	m_monocheck = nullptr;

	m_parallaxeffectsp = nullptr;
	m_parallaxeffectLabel = nullptr;
	m_parallaxeffectcheck = nullptr;

	m_skipsp = nullptr;
	m_skipLabel = nullptr;
	m_skipcheck = nullptr;

	m_solidcheck = nullptr;
	m_linecheck = nullptr;
	m_pointcheck = nullptr;
	m_pointsizesp = nullptr;
	m_pointsizeLabel = nullptr;
	m_pointsizeSlider = nullptr;
	m_powsp = nullptr;
	m_powLabel = nullptr;
	m_powSlider = nullptr;
	m_decsp = nullptr;
	m_decLabel = nullptr;
	m_decSlider = nullptr;
	m_texkindCombo = nullptr;


	m_targetsp1 = nullptr;
	m_targetsp2 = nullptr;
	m_targetcheck = nullptr;
	m_targetModelCombo = nullptr;
	m_targetBoneCombo = nullptr;

	m_nameLabel = nullptr;
	m_space01Label = nullptr;
	m_space02Label = nullptr;
	m_space03Label = nullptr;
	m_space04Label = nullptr;
	m_space05Label = nullptr;
	m_space06Label = nullptr;
	m_space07Label = nullptr;

	m_intervalsp = nullptr;
	m_intervalLabel = nullptr;
	m_intervalSlider = nullptr;

}

int CRefPosDlg::SetPosAndSize(int srcposx, int srcposy, int srcsizex, int srcsizey)
{
	m_posx = srcposx;
	m_posy = srcposy;
	m_sizex = srcsizex;
	m_sizey = srcsizey;

	return 0;
}

//int CRefPosDlg::SetFunctions(
//	void (*srcPrepairUndo)(),
//	int (*srcUpdateAfterEditAngleLimit)(int limit2boneflag, bool setcursorflag)
//)
//{
//	if (!srcPrepairUndo || !srcUpdateAfterEditAngleLimit) {
//		_ASSERT(0);
//		return 1;
//	}
//	m_PrepairUndo = srcPrepairUndo;
//	m_UpdateAfterEditAngleLimit = srcUpdateAfterEditAngleLimit;
//
//	return 0;
//}

void CRefPosDlg::SetModel(CModel* srcmodel)
{
	m_model = srcmodel;
	CreateRefPosWnd();//作成済はリターン

	Params2Dlg();

	if (m_dlgWnd && m_dlgWnd->getVisible()) {
		//if (m_st_Sc) {
		//	m_st_Sc->autoResize();
		//}
		m_dlgWnd->callRewrite();
	}
}


void CRefPosDlg::SetVisible(bool srcflag)
{
	if (srcflag) {
		if (m_dlgWnd) {//ウインドウ作成はSetModel()にて行う
			Params2Dlg();

			m_dlgWnd->setListenMouse(true);
			m_dlgWnd->setVisible(true);
			//if (m_st_Sc) {
			//	//############
			//	//2024/07/24
			//	//############
			//	//int showposline = m_dlgSc->getShowPosLine();
			//	//m_dlgSc->setShowPosLine(showposline);
			//	//コピー履歴をスクロールしてチェック-->他の右ペインウインドウを表示-->再びコピー履歴表示としたときに
			//	//ラベルは表示されたがセパレータの中にあるチェックボックスとボタンが表示されなかった
			//	//スクロールバーを少し動かすと全て表示された
			//	//スクロール処理のsetShowPosLine()から呼び出していたautoResize()が必要だった
			//	m_st_Sc->autoResize();
			//}
			m_dlgWnd->callRewrite();//2024/07/24
		}
	}
	else {
		if (m_dlgWnd) {
			m_dlgWnd->setVisible(false);
			m_dlgWnd->setListenMouse(false);

			//m_underanglelimithscroll = 0;
		}
	}
	m_visible = srcflag;
}


int CRefPosDlg::CreateRefPosWnd()
{
	//m_underanglelimithscroll = 0;

	if (m_dlgWnd) {
		return 0;//既に作成済　０リターン
	}

	if (!m_model) {
		_ASSERT(0);
		return 0;
	}


	m_dlgWnd = new OrgWindow(
		0,
		_T("RefPosDlg"),		//ウィンドウクラス名
		GetModuleHandle(NULL),	//インスタンスハンドル
		WindowPos(m_posx, m_posy),
		WindowSize(m_sizex, m_sizey),		//サイズ
		_T("RefPosDlg"),	//タイトル
		g_mainhwnd,	//親ウィンドウハンドル
		false,					//表示・非表示状態
		//70, 50, 70,				//カラー
		0, 0, 0,				//カラー
		true,					//閉じられるか否か
		true);					//サイズ変更の可否

	int labelheight;
	int labelheightL;
	int labelheightSpace;
	if (g_4kresolution) {
		labelheight = 28;
		labelheightL = 36;
	}
	else {
		labelheight = 20;
		labelheightL = 22;
	}
	labelheightSpace = labelheightL / 2;


	if (m_dlgWnd) {
		m_dlgWnd->setListenMouse(true);

		double rate1 = 0.350;
		double rate50 = 0.50;
		double diffuseratemax = 8.0;

		m_nameLabel = new OWP_Label(m_model->GetFileName(), labelheightL);
		if (!m_nameLabel) {
			_ASSERT(0);
			abort();
		}
		m_space01Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space01Label) {
			_ASSERT(0);
			abort();
		}
		m_space02Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space02Label) {
			_ASSERT(0);
			abort();
		}
		m_space03Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space03Label) {
			_ASSERT(0);
			abort();
		}
		m_space04Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space04Label) {
			_ASSERT(0);
			abort();
		}
		m_space05Label = new OWP_Label(L"--- Common Settings Below ---", labelheightL);
		if (!m_space05Label) {
			_ASSERT(0);
			abort();
		}
		m_space06Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space06Label) {
			_ASSERT(0);
			abort();
		}
		m_space07Label = new OWP_Label(L"  ", labelheightSpace);
		if (!m_space07Label) {
			_ASSERT(0);
			abort();
		}


		m_refposnumLabel = new OWP_Label(L"RefPos Num", labelheight);
		if (!m_refposnumLabel) {
			_ASSERT(0);
			abort();
		}
		m_refposnumsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_refposnumsp) {
			_ASSERT(0);
			abort();
		}
		m_refposnumSlider = new OWP_Slider((double)m_model->GetRefPosNum(), REFPOSMAXNUM, 1.0);
		if (!m_refposnumSlider) {
			_ASSERT(0);
			abort();
		}


		m_diffuseLabel = new OWP_Label(L"DiffuseRate of RefPos", labelheightL);
		if (!m_diffuseLabel) {
			_ASSERT(0);
			abort();
		}
		m_diffuseRLabel = new OWP_Label(L"Red rate", labelheight);
		if (!m_diffuseRLabel) {
			_ASSERT(0);
			abort();
		}
		m_diffuseRsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_diffuseRsp) {
			_ASSERT(0);
			abort();
		}
		m_diffuseRSlider = new OWP_Slider((double)m_model->GetRefPosDiffuseRate().x, diffuseratemax, 0.0);
		if (!m_diffuseRSlider) {
			_ASSERT(0);
			abort();
		}
		m_diffuseGLabel = new OWP_Label(L"Green rate", labelheight);
		if (!m_diffuseGLabel) {
			_ASSERT(0);
			abort();
		}
		m_diffuseGsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_diffuseGsp) {
			_ASSERT(0);
			abort();
		}
		m_diffuseGSlider = new OWP_Slider((double)m_model->GetRefPosDiffuseRate().y, diffuseratemax, 0.0);
		if (!m_diffuseGSlider) {
			_ASSERT(0);
			abort();
		}
		m_diffuseBLabel = new OWP_Label(L"Blue rate", labelheight);
		if (!m_diffuseBLabel) {
			_ASSERT(0);
			abort();
		}
		m_diffuseBsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_diffuseBsp) {
			_ASSERT(0);
			abort();
		}
		m_diffuseBSlider = new OWP_Slider((double)m_model->GetRefPosDiffuseRate().z, diffuseratemax, 0.0);
		if (!m_diffuseBSlider) {
			_ASSERT(0);
			abort();
		}
		m_diffuseALabel = new OWP_Label(L"Alpha rate", labelheight);
		if (!m_diffuseALabel) {
			_ASSERT(0);
			abort();
		}
		m_diffuseAsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_diffuseAsp) {
			_ASSERT(0);
			abort();
		}
		m_diffuseASlider = new OWP_Slider((double)m_model->GetRefPosDiffuseRate().w, 1.0, 0.0);
		if (!m_diffuseASlider) {
			_ASSERT(0);
			abort();
		}


		m_current_diffuseLabel = new OWP_Label(L"DiffuseRate of CurrentFrame", labelheightL);
		if (!m_current_diffuseLabel) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseRLabel = new OWP_Label(L"Red rate", labelheight);
		if (!m_current_diffuseRLabel) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseRsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_current_diffuseRsp) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseRSlider = new OWP_Slider((double)m_model->GetRefPosCurrentDiffuseRate().x, diffuseratemax, 0.0);
		if (!m_current_diffuseRSlider) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseGLabel = new OWP_Label(L"Green rate", labelheight);
		if (!m_current_diffuseGLabel) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseGsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_current_diffuseGsp) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseGSlider = new OWP_Slider((double)m_model->GetRefPosCurrentDiffuseRate().y, diffuseratemax, 0.0);
		if (!m_current_diffuseGSlider) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseBLabel = new OWP_Label(L"Blue rate", labelheight);
		if (!m_current_diffuseBLabel) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseBsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_current_diffuseBsp) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseBSlider = new OWP_Slider((double)m_model->GetRefPosCurrentDiffuseRate().z, diffuseratemax, 0.0);
		if (!m_current_diffuseBSlider) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseALabel = new OWP_Label(L"Alpha rate", labelheight);
		if (!m_current_diffuseALabel) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseAsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_current_diffuseAsp) {
			_ASSERT(0);
			abort();
		}
		m_current_diffuseASlider = new OWP_Slider((double)m_model->GetRefPosCurrentDiffuseRate().w, 1.0, 0.0);
		if (!m_current_diffuseASlider) {
			_ASSERT(0);
			abort();
		}



		m_rainbowLabel = new OWP_Label(L"RainbowMode", labelheight);
		if (!m_rainbowLabel) {
			_ASSERT(0);
			abort();
		}
		m_rainbowsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_rainbowsp) {
			_ASSERT(0);
			abort();
		}
		m_rainbowcheck = new OWP_CheckBoxA(L"RainbowMode", m_model->GetRefPosRainbowMode(), labelheight, false);
		if (!m_rainbowcheck) {
			_ASSERT(0);
			abort();
		}

		m_rainbowinvLabel = new OWP_Label(L"Rainbow Inverse", labelheight);
		if (!m_rainbowinvLabel) {
			_ASSERT(0);
			abort();
		}
		m_rainbowinvsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_rainbowinvsp) {
			_ASSERT(0);
			abort();
		}
		m_rainbowinvcheck = new OWP_CheckBoxA(L"Rainbow Inverse", m_model->GetRefPosRainbowInv(), labelheight, false);
		if (!m_rainbowinvcheck) {
			_ASSERT(0);
			abort();
		}


		m_rainbowtimeLabel = new OWP_Label(L"Rainbow TimeProc", labelheight);
		if (!m_rainbowtimeLabel) {
			_ASSERT(0);
			abort();
		}
		m_rainbowtimesp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_rainbowtimesp) {
			_ASSERT(0);
			abort();
		}
		m_rainbowtimecheck = new OWP_CheckBoxA(L"Rainbow TimeProc", m_model->GetRefPosRainbowTime(), labelheight, false);
		if (!m_rainbowtimecheck) {
			_ASSERT(0);
			abort();
		}

		m_monoLabel = new OWP_Label(L"NonSkinOnly", labelheight);
		if (!m_monoLabel) {
			_ASSERT(0);
			abort();
		}
		m_monosp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_monosp) {
			_ASSERT(0);
			abort();
		}
		m_monocheck = new OWP_CheckBoxA(L"Mono", m_model->GetMonoFlag(), labelheight, false);
		if (!m_monocheck) {
			_ASSERT(0);
			abort();
		}

		m_parallaxeffectLabel = new OWP_Label(L"視差エフェクト", labelheight);
		if (!m_parallaxeffectLabel) {
			_ASSERT(0);
			abort();
		}
		m_parallaxeffectsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_parallaxeffectsp) {
			_ASSERT(0);
			abort();
		}
		m_parallaxeffectcheck = new OWP_CheckBoxA(L"ParallaxEffect", m_model->GetRefPosParallaxEffect(), labelheight, false);
		if (!m_parallaxeffectcheck) {
			_ASSERT(0);
			abort();
		}

		m_skipLabel = new OWP_Label(L"顔残像スキップ", labelheight);
		if (!m_skipLabel) {
			_ASSERT(0);
			abort();
		}
		m_skipsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_skipsp) {
			_ASSERT(0);
			abort();
		}
		m_skipcheck = new OWP_CheckBoxA(L"FaceSkip", m_model->GetRefPosSkip(), labelheight, false);
		if (!m_skipcheck) {
			_ASSERT(0);
			abort();
		}

		m_intervalLabel = new OWP_Label(L"TimesPerImage", labelheight);
		if (!m_intervalLabel) {
			_ASSERT(0);
			abort();
		}
		m_intervalsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_intervalsp) {
			_ASSERT(0);
			abort();
		}
		m_intervalSlider = new OWP_Slider((double)g_RefPosRecordInterval, MAX_REFPOSRECORDINTERVAL, MIN_REFPOSRECORDINTERVAL);
		if (!m_intervalSlider) {
			_ASSERT(0);
			abort();
		}


		m_solidcheck = new OWP_CheckBoxA(L"Solid", m_model->GetRefPosSolidDisp(), labelheight, false);
		if (!m_solidcheck) {
			_ASSERT(0);
			abort();
		}
		m_linecheck = new OWP_CheckBoxA(L"Line", m_model->GetRefPosLineDisp(), labelheight, false);
		if (!m_linecheck) {
			_ASSERT(0);
			abort();
		}
		m_pointcheck = new OWP_CheckBoxA(L"Point", m_model->GetRefPosPointDisp(), labelheight, false);
		if (!m_pointcheck) {
			_ASSERT(0);
			abort();
		}
		m_pointsizeLabel = new OWP_Label(L"PointSize", labelheight);
		if (!m_pointsizeLabel) {
			_ASSERT(0);
			abort();
		}
		m_pointsizesp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_pointsizesp) {
			_ASSERT(0);
			abort();
		}
		m_pointsizeSlider = new OWP_Slider((double)m_model->GetRefPosPointSize(), 0.1, REFPOS_POINT_MAXTEXSIZE);
		if (!m_pointsizeSlider) {
			_ASSERT(0);
			abort();
		}
		m_powLabel = new OWP_Label(L"散POW", labelheight);
		if (!m_powLabel) {
			_ASSERT(0);
			abort();
		}
		m_powsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_powsp) {
			_ASSERT(0);
			abort();
		}
		//m_powSlider = new OWP_Slider((double)m_model->GetRefPosPow(), 0.1, 2.0);
		m_powSlider = new OWP_Slider((double)m_model->GetRefPosPow(), REFPOS_POINT_MINPOW, REFPOS_POINT_MAXPOW);//2026/12/27 min:0.1-->0.0
		if (!m_powSlider) {
			_ASSERT(0);
			abort();
		}
		m_decLabel = new OWP_Label(L"間引Dec", labelheight);
		if (!m_decLabel) {
			_ASSERT(0);
			abort();
		}
		m_decsp = new OWP_Separator(m_dlgWnd, true, rate1, true);
		if (!m_decsp) {
			_ASSERT(0);
			abort();
		}
		m_decSlider = new OWP_Slider((double)m_model->GetRefPosDec(), 1.0, REFPOS_POINT_MAXDEC);
		if (!m_decSlider) {
			_ASSERT(0);
			abort();
		}

		m_targetsp1 = new OWP_Separator(m_dlgWnd, true, 0.67, true);
		if (!m_targetsp1) {
			_ASSERT(0);
			abort();
		}
		m_targetsp2 = new OWP_Separator(m_dlgWnd, true, 0.50, true);
		if (!m_targetsp2) {
			_ASSERT(0);
			abort();
		}
		m_targetcheck = new OWP_CheckBoxA(L"Target", m_model->GetRefPosTargetEnable(), labelheight, false);
		if (!m_targetcheck) {
			_ASSERT(0);
			abort();
		}
		m_targetModelCombo = new OWP_ComboBoxA(L"RefPosTargetModel", labelheight);
		if (!m_targetModelCombo) {
			_ASSERT(0);
			abort();
		}
		m_targetBoneCombo = new OWP_ComboBoxA(L"RefPosTargetBone", labelheight);
		if (!m_targetBoneCombo) {
			_ASSERT(0);
			abort();
		}



		m_texkindCombo = new OWP_ComboBoxA(L"PointSprite Kind", labelheight);
		if (!m_texkindCombo) {
			_ASSERT(0);
			abort();
		}
		m_texkindCombo->addString("1234");
		m_texkindCombo->addString("Janken");
		m_texkindCombo->addString("Marukao");
		m_texkindCombo->addString("Yubisashi");
		m_texkindCombo->addString("Star");
		m_texkindCombo->setSelectedCombo(0);


		m_dlgWnd->addParts(*m_nameLabel);
		m_dlgWnd->addParts(*m_space01Label);

		m_dlgWnd->addParts(*m_refposnumsp);
		m_refposnumsp->addParts1(*m_refposnumLabel);
		m_refposnumsp->addParts2(*m_refposnumSlider);
		m_dlgWnd->addParts(*m_space02Label);

		m_dlgWnd->addParts(*m_diffuseLabel);
		m_dlgWnd->addParts(*m_diffuseRsp);
		m_diffuseRsp->addParts1(*m_diffuseRLabel);
		m_diffuseRsp->addParts2(*m_diffuseRSlider);
		m_dlgWnd->addParts(*m_diffuseGsp);
		m_diffuseGsp->addParts1(*m_diffuseGLabel);
		m_diffuseGsp->addParts2(*m_diffuseGSlider);
		m_dlgWnd->addParts(*m_diffuseBsp);
		m_diffuseBsp->addParts1(*m_diffuseBLabel);
		m_diffuseBsp->addParts2(*m_diffuseBSlider);
		m_dlgWnd->addParts(*m_diffuseAsp);
		m_diffuseAsp->addParts1(*m_diffuseALabel);
		m_diffuseAsp->addParts2(*m_diffuseASlider);

		m_dlgWnd->addParts(*m_space06Label);

		m_dlgWnd->addParts(*m_current_diffuseLabel);
		m_dlgWnd->addParts(*m_current_diffuseRsp);
		m_current_diffuseRsp->addParts1(*m_current_diffuseRLabel);
		m_current_diffuseRsp->addParts2(*m_current_diffuseRSlider);
		m_dlgWnd->addParts(*m_current_diffuseGsp);
		m_current_diffuseGsp->addParts1(*m_current_diffuseGLabel);
		m_current_diffuseGsp->addParts2(*m_current_diffuseGSlider);
		m_dlgWnd->addParts(*m_current_diffuseBsp);
		m_current_diffuseBsp->addParts1(*m_current_diffuseBLabel);
		m_current_diffuseBsp->addParts2(*m_current_diffuseBSlider);
		m_dlgWnd->addParts(*m_current_diffuseAsp);
		m_current_diffuseAsp->addParts1(*m_current_diffuseALabel);
		m_current_diffuseAsp->addParts2(*m_current_diffuseASlider);

		m_dlgWnd->addParts(*m_space07Label);


		m_dlgWnd->addParts(*m_solidcheck);
		m_dlgWnd->addParts(*m_linecheck);
		m_dlgWnd->addParts(*m_pointcheck);
		m_dlgWnd->addParts(*m_pointsizesp);
		m_pointsizesp->addParts1(*m_pointsizeLabel);
		m_pointsizesp->addParts2(*m_pointsizeSlider);
		m_dlgWnd->addParts(*m_powsp);
		m_powsp->addParts1(*m_powLabel);
		m_powsp->addParts2(*m_powSlider);
		m_dlgWnd->addParts(*m_decsp);
		m_decsp->addParts1(*m_decLabel);
		m_decsp->addParts2(*m_decSlider);
		m_dlgWnd->addParts(*m_texkindCombo);

		m_dlgWnd->addParts(*m_space03Label);

		m_dlgWnd->addParts(*m_rainbowsp);
		m_rainbowsp->addParts1(*m_rainbowLabel);
		m_rainbowsp->addParts2(*m_rainbowcheck);

		m_dlgWnd->addParts(*m_rainbowinvsp);
		m_rainbowsp->addParts1(*m_rainbowinvLabel);
		m_rainbowsp->addParts2(*m_rainbowinvcheck);

		m_dlgWnd->addParts(*m_rainbowtimesp);
		m_rainbowsp->addParts1(*m_rainbowtimeLabel);
		m_rainbowsp->addParts2(*m_rainbowtimecheck);

		m_dlgWnd->addParts(*m_monosp);
		m_monosp->addParts1(*m_monoLabel);
		m_monosp->addParts2(*m_monocheck);

		m_dlgWnd->addParts(*m_parallaxeffectsp);
		m_parallaxeffectsp->addParts1(*m_parallaxeffectLabel);
		m_parallaxeffectsp->addParts2(*m_parallaxeffectcheck);

		m_dlgWnd->addParts(*m_skipsp);
		m_skipsp->addParts1(*m_skipLabel);
		m_skipsp->addParts2(*m_skipcheck);


		m_dlgWnd->addParts(*m_space04Label);

		m_dlgWnd->addParts(*m_targetsp1);
		m_targetsp1->addParts1(*m_targetsp2);
		m_targetsp1->addParts2(*m_targetBoneCombo);
		m_targetsp2->addParts1(*m_targetcheck);
		m_targetsp2->addParts2(*m_targetModelCombo);


		m_dlgWnd->addParts(*m_space05Label);

		m_dlgWnd->addParts(*m_intervalsp);
		m_intervalsp->addParts1(*m_intervalLabel);
		m_intervalsp->addParts2(*m_intervalSlider);


		//############
		//ComboBox
		//############
		m_texkindCombo->setButtonListener([=, this]() {
			int comboid = m_texkindCombo->trackPopUpMenu();
			if ((comboid >= 0) && (m_model != nullptr)) {
				//m_model->SetRefPosTexKind(comboid);
				//m_model->RemakeConstantBuffers();

				PostMessage(g_mainhwnd, WM_COMMAND, (ID_RMENU_0 + MENUOFFSET_REFPOSDLG), (LPARAM)comboid);
			}
			});
		m_targetModelCombo->setButtonListener([=, this]() {
			int comboid = m_targetModelCombo->trackPopUpMenu() - 1;
			if ((comboid >= 0) && (m_model != nullptr)) {
				//string modelname = m_targetModelCombo->getSelectedComboStr();
				MODELELEM targetme = g_chascene->GetModelElem(comboid);
				if (targetme.modelptr != nullptr) {
					m_model->SetRefPosTargetModel(targetme.modelptr);
					
					Params2Dlg_TargetBoneCombo();//モデルが変わったのでボーンも変わる
					m_targetBoneCombo->setSelectedCombo(0);//モデルが変わったのでボーンコンボを初期化
					m_targetBoneCombo->callRewrite();//呼ばないと古い情報が表示に残る
					m_model->SetRefPosTargetBone(nullptr);

				}
			}
			else {
				m_model->SetRefPosTargetModel(nullptr);
				m_model->SetRefPosTargetBone(nullptr);
			}
			});
		m_targetBoneCombo->setButtonListener([=, this]() {
			int comboid = m_targetBoneCombo->trackPopUpMenu() - 1;
			if ((comboid >= 0) && (m_model != nullptr)) {
				string bonename = m_targetBoneCombo->getSelectedComboStr();
				CModel* targetmodel = m_model->GetRefPosTargetModel();
				CBone* targetbone = targetmodel->FindBoneByName(bonename);
				if ((targetmodel != nullptr) && (targetbone != nullptr)) {
					m_model->SetRefPosTargetBone(targetbone);
				}
			}
			else {
				m_model->SetRefPosTargetBone(nullptr);
			}
			});

		//##########
		//Slider
		//##########
		m_refposnumSlider->setCursorListener([=, this]() {
			double value = m_refposnumSlider->getValue();
			int setvalue = (int)(value + 0.0001);
			if (m_model != nullptr) {
				m_model->SetRefPosNum(setvalue);
			}
			m_refposnumSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
			});
		m_intervalSlider->setCursorListener([=, this]() {
			double value = m_intervalSlider->getValue();
			int setvalue = (int)(value + 0.0001);
			g_RefPosRecordInterval = setvalue;
			m_intervalSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
			});

		m_diffuseRSlider->setCursorListener([=, this]() {
			double value = m_diffuseRSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.x = (float)value;
				m_model->SetRefPosDiffuseRate(newrate);
			}
			});
		m_diffuseGSlider->setCursorListener([=, this]() {
			double value = m_diffuseGSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.y = (float)value;
				m_model->SetRefPosDiffuseRate(newrate);
			}
			});
		m_diffuseBSlider->setCursorListener([=, this]() {
			double value = m_diffuseBSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.z = (float)value;
				m_model->SetRefPosDiffuseRate(newrate);
			}
			});
		m_diffuseASlider->setCursorListener([=, this]() {
			double value = m_diffuseASlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.w = (float)value;
				m_model->SetRefPosDiffuseRate(newrate);
			}
			});

		m_current_diffuseRSlider->setCursorListener([=, this]() {
			double value = m_current_diffuseRSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosCurrentDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.x = (float)value;
				m_model->SetRefPosCurrentDiffuseRate(newrate);
			}
			});
		m_current_diffuseGSlider->setCursorListener([=, this]() {
			double value = m_current_diffuseGSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosCurrentDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.y = (float)value;
				m_model->SetRefPosCurrentDiffuseRate(newrate);
			}
			});
		m_current_diffuseBSlider->setCursorListener([=, this]() {
			double value = m_current_diffuseBSlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosCurrentDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.z = (float)value;
				m_model->SetRefPosCurrentDiffuseRate(newrate);
			}
			});
		m_current_diffuseASlider->setCursorListener([=, this]() {
			double value = m_current_diffuseASlider->getValue();
			if (m_model != nullptr) {
				ChaVector4 currentrate = m_model->GetRefPosCurrentDiffuseRate();
				ChaVector4 newrate = currentrate;
				newrate.w = (float)value;
				m_model->SetRefPosCurrentDiffuseRate(newrate);
			}
			});


		m_pointsizeSlider->setCursorListener([=, this]() {
			double value = m_pointsizeSlider->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosPointSize((float)value);
			}
			});
		m_powSlider->setCursorListener([=, this]() {
			double value = m_powSlider->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosPow((float)value);
			}
			});
		m_decSlider->setCursorListener([=, this]() {
			double value = m_decSlider->getValue();
			int setvalue = (int)(value + 0.0001);
			if (m_model != nullptr) {
				m_model->SetRefPosDec(setvalue);
			}
			m_decSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
			});

		//########
		//Check
		//########
		m_rainbowcheck->setButtonListener([=, this]() {
			bool value = m_rainbowcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosRainbowMode(value);
			}
			});
		m_rainbowinvcheck->setButtonListener([=, this]() {
			bool value = m_rainbowinvcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosRainbowInv(value);
			}
			});
		m_rainbowtimecheck->setButtonListener([=, this]() {
			bool value = m_rainbowtimecheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosRainbowTime(value);
			}
			});
		m_monocheck->setButtonListener([=, this]() {
			bool value = m_monocheck->getValue();
			if (m_model != nullptr) {
				m_model->SetMonoFlag(value);
			}
			});
		m_parallaxeffectcheck->setButtonListener([=, this]() {
			bool value = m_parallaxeffectcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosParallaxEffect(value);
			}
			});
		m_skipcheck->setButtonListener([=, this]() {
			bool value = m_skipcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosSkip(value);
			}
			});


		m_solidcheck->setButtonListener([=, this]() {
			bool value = m_solidcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosSolidDisp(value);
			}
			});
		m_linecheck->setButtonListener([=, this]() {
			bool value = m_linecheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosLineDisp(value);
			}
			});
		m_pointcheck->setButtonListener([=, this]() {
			bool value = m_pointcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosPointDisp(value);
			}
			});
		m_targetcheck->setButtonListener([=, this]() {
			bool value = m_targetcheck->getValue();
			if (m_model != nullptr) {
				m_model->SetRefPosTargetEnable(value);
			}
			});

		m_dlgWnd->setSize(WindowSize(m_sizex, m_sizey));
		m_dlgWnd->setPos(WindowPos(m_posx, m_posy));

		//１クリック目問題対応
		m_dlgWnd->refreshPosAndSize();

		m_dlgWnd->callRewrite();
	}
	else {
		_ASSERT(0);
		return 1;
	}

	return 0;



}

int CRefPosDlg::Params2Dlg()
{
	if ((m_dlgWnd != nullptr) && (m_model != nullptr)) {
		if (m_nameLabel) {
			m_nameLabel->setName(m_model->GetFileName());
		}

		int refposnum = m_model->GetRefPosNum();
		if (m_refposnumSlider != nullptr) {
			int setvalue = (int)(refposnum + 0.0001);
			setvalue = min(REFPOSMAXNUM, setvalue);
			setvalue = max(1, setvalue);
			m_refposnumSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
		}

		if (m_intervalSlider != nullptr) {
			int setvalue = (int)(g_RefPosRecordInterval + 0.0001);
			setvalue = min((int)MAX_REFPOSRECORDINTERVAL, setvalue);
			setvalue = max((int)MIN_REFPOSRECORDINTERVAL, setvalue);
			m_intervalSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
		}

		ChaVector4 diffuserate = m_model->GetRefPosDiffuseRate();
		if (m_diffuseRSlider != nullptr) {
			m_diffuseRSlider->setValue((double)diffuserate.x, false);
		}
		if (m_diffuseGSlider != nullptr) {
			m_diffuseGSlider->setValue((double)diffuserate.y, false);
		}
		if (m_diffuseBSlider != nullptr) {
			m_diffuseBSlider->setValue((double)diffuserate.z, false);
		}
		if (m_diffuseASlider != nullptr) {
			m_diffuseASlider->setValue((double)diffuserate.w, false);
		}


		ChaVector4 current_diffuserate = m_model->GetRefPosCurrentDiffuseRate();
		if (m_current_diffuseRSlider != nullptr) {
			m_current_diffuseRSlider->setValue((double)current_diffuserate.x, false);
		}
		if (m_current_diffuseGSlider != nullptr) {
			m_current_diffuseGSlider->setValue((double)current_diffuserate.y, false);
		}
		if (m_current_diffuseBSlider != nullptr) {
			m_current_diffuseBSlider->setValue((double)current_diffuserate.z, false);
		}
		if (m_current_diffuseASlider != nullptr) {
			m_current_diffuseASlider->setValue((double)current_diffuserate.w, false);
		}


		bool rainbowmode = m_model->GetRefPosRainbowMode();
		if (m_rainbowcheck != nullptr) {
			m_rainbowcheck->setValue(rainbowmode, false);
		}
		bool rainbowinv = m_model->GetRefPosRainbowInv();
		if (m_rainbowinvcheck != nullptr) {
			m_rainbowinvcheck->setValue(rainbowinv, false);
		}
		bool rainbowtime = m_model->GetRefPosRainbowTime();
		if (m_rainbowtimecheck != nullptr) {
			m_rainbowtimecheck->setValue(rainbowtime, false);
		}
		bool monoflag = m_model->GetMonoFlag();
		if (m_monocheck != nullptr) {
			m_monocheck->setValue(monoflag, false);

			//シェーダーの対応具合：非スキンモデルだけMonoDispモードに対応
			if (m_model->GetNoBoneFlag() || !m_model->ExistCurrentMotion()) {
				m_monocheck->setActive(true);
			}
			else {
				//スキンモデルの場合は　Monoチェックボックスを非アクティブにする
				m_monocheck->setActive(false);
			}
		}
		bool parallaxeffectflag = m_model->GetRefPosParallaxEffect();
		if (m_parallaxeffectcheck != nullptr) {
			m_parallaxeffectcheck->setValue(parallaxeffectflag, false);
		}
		bool skipflag = m_model->GetRefPosSkip();
		if (m_skipcheck != nullptr) {
			m_skipcheck->setValue(skipflag, false);
		}
		bool targetflag = m_model->GetRefPosTargetEnable();
		if (m_targetcheck != nullptr) {
			m_targetcheck->setValue(targetflag, false);
		}




		bool soliddisp = m_model->GetRefPosSolidDisp();
		if (m_solidcheck != nullptr) {
			m_solidcheck->setValue(soliddisp, false);
		}
		bool linedisp = m_model->GetRefPosLineDisp();
		if (m_linecheck != nullptr) {
			m_linecheck->setValue(linedisp, false);
		}
		bool pointdisp = m_model->GetRefPosPointDisp();
		if (m_pointcheck != nullptr) {
			m_pointcheck->setValue(pointdisp, false);
		}

		float pointsize = m_model->GetRefPosPointSize();
		if (m_pointsizeSlider != nullptr) {
			m_pointsizeSlider->setValue((double)pointsize, false);
		}
		float sanpow = m_model->GetRefPosPow();
		if (m_powSlider != nullptr) {
			m_powSlider->setValue((double)sanpow, false);
		}
		int decnum = m_model->GetRefPosDec();
		if (m_decSlider != nullptr) {
			int setvalue = (int)(decnum + 0.0001);
			setvalue = min((int)REFPOS_POINT_MAXDEC, setvalue);
			setvalue = max(1, setvalue);
			m_decSlider->setValue((double)setvalue, false);//intに丸めてセットし直し
		}

		int texkind = m_model->GetRefPosTexKind();
		if (m_texkindCombo != nullptr) {
			m_texkindCombo->setSelectedCombo(texkind);
		}

		Params2Dlg_TargetModelCombo();
		Params2Dlg_TargetBoneCombo();

		
		m_dlgWnd->callRewrite();
	}
	else {
		//_ASSERT(0);
		int dbgflag1 = 1;
	}

	return 0;
}


int CRefPosDlg::Params2Dlg_TargetModelCombo()
{
	CModel* targetmodel = m_model->GetRefPosTargetModel();
	if (m_targetModelCombo != nullptr) {
		m_targetModelCombo->ResetCombo();
		m_targetModelCombo->addString("    ");

		int findselected = -1;
		int modelnum = g_chascene->GetModelNum();
		int modelindex;
		for (modelindex = 0; modelindex < modelnum; modelindex++) {
			MODELELEM curmodelelem = g_chascene->GetModelElem(modelindex);
			if (curmodelelem.modelptr != nullptr) {
				WCHAR modelname[MAX_PATH] = { 0L };
				wcscpy_s(modelname, MAX_PATH, curmodelelem.modelptr->GetFileName());
				char mbmodelname[MAX_PATH] = { 0 };
				WideCharToMultiByte(CP_ACP, 0, modelname, -1, mbmodelname, MAX_PATH, NULL, NULL);
				m_targetModelCombo->addString(mbmodelname);

				if ((targetmodel != nullptr) && (targetmodel == curmodelelem.modelptr)) {
					findselected = modelindex;
				}
			}
			else {
				m_targetModelCombo->addString("invalid name");
			}
		}

		if (findselected >= 0) {
			m_targetModelCombo->setSelectedCombo(findselected + 1);
		}
		else {
			m_targetModelCombo->setSelectedCombo(0);
			m_model->SetRefPosTargetModel(nullptr);
		}
	}
	else {
		m_model->SetRefPosTargetModel(nullptr);
	}
	return 0;
}
int CRefPosDlg::Params2Dlg_TargetBoneCombo()
{
	CModel* targetmodel = m_model->GetRefPosTargetModel();
	CBone* targetbone = m_model->GetRefPosTargetBone();
	if (m_targetBoneCombo != nullptr) {
		m_targetBoneCombo->ResetCombo();
		m_targetBoneCombo->addString("    ");

		if (targetmodel != nullptr) {
			int findselected = -1;
			int bonenum = targetmodel->GetBoneListSize();
			int boneindex;
			for (boneindex = 0; boneindex < bonenum; boneindex++) {
				CBone* chkbone = targetmodel->GetBoneByZeroBaseIndex(boneindex);
				if (chkbone != nullptr) {
					string bonename = chkbone->GetBoneName();
					m_targetBoneCombo->addString(bonename);
					if ((targetbone != nullptr) && (targetbone == chkbone)) {
						findselected = boneindex;
					}
				}
				else {
					m_targetBoneCombo->addString("invalid name");
				}
			}
			if (findselected >= 0) {
				m_targetBoneCombo->setSelectedCombo(findselected + 1);
			}
			else {
				m_targetBoneCombo->setSelectedCombo(0);
				m_model->SetRefPosTargetBone(nullptr);
			}
		}
		else {
			m_model->SetRefPosTargetBone(nullptr);
		}
	}
	else {
		m_model->SetRefPosTargetBone(nullptr);
	}
	return 0;
}

const HWND CRefPosDlg::GetHWnd()
{
	if (!m_dlgWnd) {
		return NULL;
	}
	else {
		return m_dlgWnd->getHWnd();
	}
}

const bool CRefPosDlg::GetVisible()
{
	if (!m_dlgWnd) {
		return false;
	}
	else {
		return m_dlgWnd->getVisible();
	}
}
void CRefPosDlg::ListenMouse(bool srcflag)
{
	if (!m_dlgWnd) {
		return;
	}
	else {
		m_dlgWnd->setListenMouse(srcflag);
	}
}

void CRefPosDlg::CallRewrite()
{
	if (m_dlgWnd && m_dlgWnd->getVisible()) {
		m_dlgWnd->callRewrite();
	}
}
