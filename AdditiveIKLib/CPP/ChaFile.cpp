#include "stdafx.h"
#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#include <string.h>
#include <wchar.h>
#include <ctype.h>
#include <malloc.h>
#include <memory.h>

#include <windows.h>
#include <crtdbg.h>

#include <ChaFile.h>

#include <Bone.h>
#include <GrassElem.h>
#include <Model.h>
#include <MQOObject.h>
#include <MQOMaterial.h>
#include <ChaCamera.h>
#include <ChaScene.h>

#include "..\\BTMANAGER\\BPWorld.h"
#include <ImpFile.h>
#include <GColiFile.h>
#include <GrassFile.h>
#include <RigidElemFile.h>

#include <FBXFile.h>
#include <lmtFile.h>
#include <RigFile.h>
#include <LIMFIle.h>
#include <DispGroupFile.h>
#include <ShaderTypeFile.h>
#include <MAFile.h>

#include <FootRigDlg.h>
#include <gltfLoader.h>

#include "..\\..\\AdditiveIK\FrameCopyDlg.h"
//#include "..\\..\\AdditiveIK\StructHistory.h"


#include <GlobalVar.h>

#define DBGH
#include <dbg.h>

using namespace std;

extern ChaScene* g_chascene;
extern HWND g_mainhwnd;//アプリケーションウインドウハンドル AdditiveIK.cpp
extern float g_tmpmqomult;
extern WCHAR g_tmpmqopath[MULTIPATH];
extern ChaCamera g_chacamera;

//extern int g_lightSlot;
//extern int g_shadowmap_slotno;
//extern int g_skyindex;
//extern int g_fogindex;
//extern int g_dofindex;

CChaFile::CChaFile()
{
	InitParams();
}

CChaFile::~CChaFile()
{
	DestroyObjs();
}

int CChaFile::InitParams()
{
	CXMLIO::InitParams();
	m_modelindex.clear();
	ZeroMemory( m_newdirname, sizeof( WCHAR ) * MAX_PATH );

	ZeroMemory( m_wloaddir, sizeof( WCHAR ) * MAX_PATH );
	ZeroMemory( m_mloaddir, sizeof( char ) * MAX_PATH );

	m_FbxFunc = nullptr;
	m_RefFunc = nullptr;
	m_ImpFunc = nullptr;
	m_GcoFunc = nullptr;
	m_GrassFunc = nullptr;
	m_ReMenu = nullptr;
	m_RgdMenu = nullptr;
	m_MorphMenu = nullptr;
	m_ImpMenu = nullptr;

	m_motspeed = 1.0f;

	m_footrigdlg = nullptr;

	m_refpostargetmap.clear();

	return 0;
}

int CChaFile::DestroyObjs()
{
	CXMLIO::DestroyObjs();

	InitParams();

	return 0;
}

int CChaFile::WriteChaFile(bool limitdegflag, BPWorld* srcbpw, WCHAR* projdir, WCHAR* projname, 
	std::vector<MODELELEM>& srcmodelindex, float srcmotspeed, 
	unordered_map<CModel*, CFrameCopyDlg*> srcselbonedlgmap,
	std::vector<CGrassElem*> srcgrasselemvec,
	DOLLYELEM2* srccameraonload)
{
	m_modelindex = srcmodelindex;
	m_mode = XMLIO_WRITE;

	if (!srcbpw || !projdir || !projname || !srccameraonload) {
		_ASSERT(0);
		return 1;
	}


	WCHAR strpath[MAX_PATH];
	swprintf_s( strpath, MAX_PATH, L"%s\\%s\\%s.cha", projdir, projname, projname );


	swprintf_s( m_newdirname, MAX_PATH, L"%s\\%s", projdir, projname );
	DWORD fattr;
	fattr = GetFileAttributes( m_newdirname );
	if( (fattr == -1) || ((fattr & FILE_ATTRIBUTE_DIRECTORY) == 0) ){
		int bret;
		bret = CreateDirectory( m_newdirname, NULL );
		if( bret == 0 ){
			::MessageBox( NULL, L"ディレクトリの作成に失敗しました。\n書き込み禁止ディレクトリの可能性があります。\n保存場所を変えて再試行してみてください。", L"エラー", MB_OK );
			_ASSERT( 0 );
			return 1;
		}
	}


	m_hfile = CreateFile( strpath, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
		FILE_FLAG_SEQUENTIAL_SCAN, NULL );
	if( m_hfile == INVALID_HANDLE_VALUE ){
		DbgOut( L"ChaFile : WriteChaFile : file open error !!!\n" );
		_ASSERT( 0 );
		return 1;
	}


	CallF( Write2File( "<?xml version=\"1.0\" encoding=\"Shift_JIS\"?>\r\n<CHA>\r\n" ), return 1 );  
	CallF( WriteFileInfo(), return 1 );

	//CallF( Write2File( "  <MotSpeed>%f</MotSpeed>\r\n", srcmotspeed ), return 1 );


	char mprojname[256];
	ZeroMemory( mprojname, sizeof( char ) * 256 );
	WideCharToMultiByte( CP_ACP, 0, projname, -1, mprojname, 256, NULL, NULL );
	char gconame[MAX_PATH];
	ZeroMemory( gconame, sizeof( char ) * MAX_PATH );
	sprintf_s( gconame, MAX_PATH, "%s.gco", mprojname );
	CallF( Write2File( "  <GcoFile>%s</GcoFile>\r\n", gconame ), return 1 );

	WCHAR wgconame[MAX_PATH] = {0L};
	swprintf_s( wgconame, MAX_PATH, L"%s\\%s.gco", m_newdirname, projname );
	CGColiFile gcofile;
	CallF( gcofile.WriteGColiFile( wgconame, srcbpw ), return 1 );

	
	WCHAR wgrassname[MAX_PATH] = { 0L };
	swprintf_s(wgrassname, MAX_PATH, L"%s\\%s.gra", m_newdirname, projname);
	CGrassFile grassfile;
	CallF(grassfile.WriteGrassFile(wgrassname), return 1);

	CallF(Write2File("  <UpdateThreads>%d</UpdateThreads>\r\n", g_UpdateMatrixThreads), return 1);
	CallF(Write2File("  <BtThreads>%d</BtThreads>\r\n", g_BtThreads), return 1);

	CallF(Write2File("  <BoneMarkDisp>%d</BoneMarkDisp>\r\n", g_bonemarkflag), return 1);
	CallF(Write2File("  <RigidMarkDisp>%d</RigidMarkDisp>\r\n", g_rigidmarkflag), return 1);
	CallF(Write2File("  <SelectModel>%d</SelectModel>\r\n", g_curmodelmenuindex), return 1);

	CallF(Write2File("  <ProjFov>%.3f</ProjFov>\r\n", g_chacamera.GetFovY() * 180.0f / (float)PI), return 1);
	CallF(Write2File("  <ProjNear>%.3f</ProjNear>\r\n", g_chacamera.GetProjNear()), return 1);
	CallF(Write2File("  <ProjFar>%.3f</ProjFar>\r\n", g_chacamera.GetProjFar()), return 1);

	CallF(Write2File("  <PickDistRate>%.2f</PickDistRate>\r\n", g_pickdistrate), return 1);
	CallF(Write2File("  <EditRate>%.3f</EditRate>\r\n", g_physicsmvrate), return 1);
	CallF(Write2File("  <PlayingSpeed>%.3f</PlayingSpeed>\r\n", g_dspeed), return 1);
	CallF(Write2File("  <PhysicalLimitScale>%.3f</PhysicalLimitScale>\r\n", g_physicalLimitScale), return 1);
	CallF(Write2File("  <BtMovableRate>%d</BtMovableRate>\r\n", g_physicalMovableRate), return 1);

	CallF(Write2File("  <CameraPos>%.3f, %.3f, %.3f</CameraPos>\r\n", 
		srccameraonload->elem1.camerapos.x,
		srccameraonload->elem1.camerapos.y, 
		srccameraonload->elem1.camerapos.z), return 1);
	CallF(Write2File("  <CameraTarget>%.3f, %.3f, %.3f</CameraTarget>\r\n",
		srccameraonload->elem1.cameratarget.x,
		srccameraonload->elem1.cameratarget.y,
		srccameraonload->elem1.cameratarget.z), return 1);
	CallF(Write2File("  <CameraUpVec>%.3f, %.3f, %.3f</CameraUpVec>\r\n",
		srccameraonload->upvec.x,
		srccameraonload->upvec.y,
		srccameraonload->upvec.z), return 1);
	CallF(Write2File("  <CameraDist>%.3f</CameraDist>\r\n", g_chacamera.GetCamDist()), return 1);

	
	CallF(Write2File("  <CameraAlwaysLock>%d</CameraAlwaysLock>\r\n", g_chacamera.GetCamTargetFlag()), return 1);
	CallF(Write2File("  <CameraMoveEye>%d</CameraMoveEye>\r\n", (g_chacamera.GetCamMoveEyePos() ? 1 : 0)), return 1);
	CallF(Write2File("  <CameraControlHeight>%d</CameraControlHeight>\r\n", g_chacamera.GetCameraHeightFlag()), return 1);
	CallF(Write2File("  <CameraHeight>%.3f</CameraHeight>\r\n", g_chacamera.GetCameraHeight()), return 1);
	CallF(Write2File("  <CameraSpeed>%.3f</CameraSpeed>\r\n", g_chacamera.GetCameraSpeed()), return 1);
	if (g_chacamera.GetCameraGModel() != nullptr) {
		char mbname[MAX_PATH] = { 0 };
		WCHAR wname[MAX_PATH] = { 0L };
		wcscpy_s(wname, MAX_PATH, g_chacamera.GetCameraGModel()->GetModelFolder());
		WideCharToMultiByte(CP_ACP, 0, wname, -1, mbname, MAX_PATH, NULL, NULL);
		CallF(Write2File("  <CameraGModelFolder>%s</CameraGModelFolder>\r\n", mbname), return 1);

		char mbname2[MAX_PATH] = { 0 };
		WCHAR wname2[MAX_PATH] = { 0L };
		wcscpy_s(wname2, MAX_PATH, g_chacamera.GetCameraGModel()->GetFileName());
		WideCharToMultiByte(CP_ACP, 0, wname2, -1, mbname2, MAX_PATH, NULL, NULL);
		CallF(Write2File("  <CameraGModelName>%s</CameraGModelName>\r\n", mbname2), return 1);

		int cameraanimmode = g_chacamera.GetCameraAnimMode();
		CallF(Write2File("  <CameraAnimMode>%d</CameraAnimMode>\r\n", cameraanimmode), return 1);
	}


	CallF(Write2File("  <AKScale>%.3f</AKScale>\r\n", g_akscale), return 1);
	CallF(Write2File("  <BtVScaleOnLimitEul>%.3f</BtVScaleOnLimitEul>\r\n", g_physicalVeloScale), return 1);

	CallF(Write2File("  <BoneAxis>%d</BoneAxis>\r\n", g_boneaxis), return 1);


	CallF(Write2File("  <2L_LOD0>%.2f</2L_LOD0>\r\n", g_lodrate2L[CHKINVIEW_LOD0]), return 1);
	CallF(Write2File("  <2L_LOD1>%.2f</2L_LOD1>\r\n", g_lodrate2L[CHKINVIEW_LOD1]), return 1);

	CallF(Write2File("  <3L_LOD0>%.2f</3L_LOD0>\r\n", g_lodrate3L[CHKINVIEW_LOD0]), return 1);
	CallF(Write2File("  <3L_LOD1>%.2f</3L_LOD1>\r\n", g_lodrate3L[CHKINVIEW_LOD1]), return 1);
	CallF(Write2File("  <3L_LOD2>%.2f</3L_LOD2>\r\n", g_lodrate3L[CHKINVIEW_LOD2]), return 1);

	CallF(Write2File("  <4L_LOD0>%.2f</4L_LOD0>\r\n", g_lodrate4L[CHKINVIEW_LOD0]), return 1);
	CallF(Write2File("  <4L_LOD1>%.2f</4L_LOD1>\r\n", g_lodrate4L[CHKINVIEW_LOD1]), return 1);
	CallF(Write2File("  <4L_LOD2>%.2f</4L_LOD2>\r\n", g_lodrate4L[CHKINVIEW_LOD2]), return 1);
	CallF(Write2File("  <4L_LOD2>%.2f</4L_LOD3>\r\n", g_lodrate4L[CHKINVIEW_LOD3]), return 1);

	int ikstopalloff = (g_ikstop_alloff == true) ? 1 : 0;
	CallF(Write2File("  <IKStopAllOFF>%d</IKStopAllOFF>\r\n", ikstopalloff), return 1);
	CallF(Write2File("  <RefPosInterval>%d</RefPosInterval>\r\n", g_RefPosRecordInterval), return 1);


	CallF(Write2File("  <LightSlot>%d</LightSlot>\r\n", g_lightSlot), return 1);
	CallF(Write2File("  <ShadowSlot>%d</ShadowSlot>\r\n", g_shadowmap_slotno), return 1);
	CallF(Write2File("  <SkySlot>%d</SkySlot>\r\n", g_skyindex), return 1);
	CallF(Write2File("  <FogSlot>%d</FogSlot>\r\n", g_fogindex), return 1);
	CallF(Write2File("  <DofSlot>%d</DofSlot>\r\n", g_dofindex), return 1);
	//LightSlot, ShadowSlot, SkySlot, FogSlot, DofSlot


	int modelnum = (int)m_modelindex.size();
	int modelcnt;
	for( modelcnt = 0; modelcnt < modelnum; modelcnt++ ){
		MODELELEM curme = m_modelindex[ modelcnt ];
		CGrassElem* curgrasselem = nullptr;
		if (curme.modelptr && curme.modelptr->GetGrassFlag()) {
			int grasselemnum = (int)srcgrasselemvec.size();
			int grasselemindex;
			for (grasselemindex = 0; grasselemindex < grasselemnum; grasselemindex++) {
				CGrassElem* chkgrasselem = srcgrasselemvec[grasselemindex];
				if (chkgrasselem && chkgrasselem->GetGrass() && chkgrasselem->GetGrass() == curme.modelptr) {
					curgrasselem = chkgrasselem;
					break;
				}
			}
		}
		else {
			curgrasselem = nullptr;
		}
		CallF(WriteChara(limitdegflag, &curme, projname, srcselbonedlgmap, curgrasselem), return 1 );
	}

	CallF( Write2File( "</CHA>\r\n" ), return 1 );

	return 0;
}

int CChaFile::WriteFileInfo()
{

	//CallF( Write2File( "  <FileInfo>\r\n    <kind>ChatCats3D_ProjectFile</kind>\r\n    <version>1001</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n" ), return 1 );
	//version 1002 : 2023/03/24 1.2.0.17 RC2
	//CallF(Write2File("  <FileInfo>\r\n    <kind>ChatCats3D_ProjectFile</kind>\r\n    <version>1002</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1003 : 2023/03/24 1.2.0.17 RC3
	//CallF(Write2File("  <FileInfo>\r\n    <kind>ChatCats3D_ProjectFile</kind>\r\n    <version>1003</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1004 : 2023/07/21 1.2.0.23へ向けて
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1005</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1006 : 2024/04/03 1.0.0.14へ向けて  <PickDistRate>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1006</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1007 : 2024/04/17 1.0.0.16へ向けて  <EditRate>, <PlayingSpeed>, <PhysicalLimitScale>, <CameraDist>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1007</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1008 : 2024/04/22 1.0.0.17へ向けて  <4L_LOD*>, <BoneAxis>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1008</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1009 : 2024/04/23 1.0.0.17へ向けて  <AKScale>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1009</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1010 : 2024/05/02 1.0.0.19へ向けて  <BtMovableRate>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1010</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1011 : 2024/05/04 1.0.0.19へ向けて  <BtVScaleOnLimitEul>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1011</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1012 : 2024/05/12 1.0.0.20へ向けて  <GrassFlag>, <GrassMat>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1012</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1013 : 2025/02/11 1.0.0.38へ向けて  <CameraPos>, <CameraTarget>, <CameraUpVec>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1013</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1014 : 2025/09/15 1.0.0.52へ向けて  <ModelDisp>, <BoneMarkDisp>, <RigidMarkDisp>, <SelectModel>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1014</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1015 : 2026/01/01 1.0.0.57へ向けて  <IKStopAllOFF>追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1015</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1016 : 2026/04/25 1.0.0.66へ向けて  ChaCameraの不足分追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1016</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1017 : 2026/04/25 1.0.0.67へ向けて  RefPosMaxNum追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1017</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1018 : 2026/05/23 1.0.0.70へ向けて  RefPosDiffuseRate*, RefPosRainbow追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1018</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1019 : 2026/05/24 1.0.0.70へ向けて  RefPosRainbowInv, RefPosRainbowTime追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1019</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1020 : 2026/05/30 1.0.0.71へ向けて  RefPosInterval追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1020</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1021 : 2026/05/31 1.0.0.71へ向けて  RefPosLineDisp追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1021</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1022 : 2026/06/06 1.0.0.72へ向けて  MonoDisp追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1022</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1023 : 2026/06/06 1.0.0.72へ向けて  MonoDisp追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1023</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1024 : 2026/06/08 1.0.0.73へ向けて  RefPosParallaxEffect追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1024</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1025 : 2026/06/20 1.0.0.74へ向けて  RefPosSolidDisp, RefPosPointDisp追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1025</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1026 : 2026/06/21 1.0.0.74へ向けて  RefPosCurrentDiffuseRate*追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1026</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1027 : 2026/07/04 1.0.0.75へ向けて  RefPosPointSize, RefPosPower追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1027</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1028 : 2026/07/12 1.0.0.76へ向けて  RefPosKind, RefPosDec, RefPosFaceSkip追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1028</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1029 : 2026/07/20 1.0.0.77へ向けて  LightSlot, ShadowSlot, SkySlot, FogSlot, DofSlot追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1029</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1030 : 2026/07/20 1.0.0.78へ向けて  GrassShapeScaleX, GrassShapeScaleY, GrassShapeScaleZ, GrassDiffuseRateR, GrassDiffuseRateG, GrassDiffuseRateB, GrassDiffuseRateA, GrassBendScale追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1030</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1031 : 2026/07/20 1.0.0.84へ向けて  UpdateThreads, BtThreads追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1031</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1032 : 2026/12/06 1.0.0.85へ向けて  CameraSpeed追加
	//CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1032</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);
	//version 1033 : 2026/12/20 1.0.0.86へ向けて  RefPosTargetEnable, RefPosTargetModel, RefPosTargetBone追加
	CallF(Write2File("  <FileInfo>\r\n    <kind>AdditiveIK_ProjectFile</kind>\r\n    <version>1033</version>\r\n    <type>0</type>\r\n  </FileInfo>\r\n"), return 1);

	
	CallF( Write2File( "  <ProjectInfo>\r\n" ), return 1 );
	CallF(Write2File("    <CharaNum>%d</CharaNum>\r\n", (int)m_modelindex.size()), return 1);
	CallF( Write2File( "  </ProjectInfo>\r\n" ), return 1 );

	return 0;
}

int CChaFile::WriteChara(bool limitdegflag, MODELELEM* srcme, WCHAR* projname, 
	unordered_map<CModel*, CFrameCopyDlg*> srcselbonedlgmap,
	CGrassElem* srcgrasselem)
{
	if (!srcme || !projname) {
		_ASSERT(0);
		return 1;
	}

	char filename[MAX_PATH] = {0};
	char modelfolder[MAX_PATH] = {0};

	CModel* curmodel = srcme->modelptr;
	if (!curmodel) {
		_ASSERT(0);
		return 1;
	}


	WideCharToMultiByte( CP_ACP, 0, curmodel->GetFileName(), -1, filename, MAX_PATH, NULL, NULL );
	WideCharToMultiByte( CP_ACP, 0, curmodel->GetModelFolder(), -1, modelfolder, MAX_PATH, NULL, NULL );
	CallF( Write2File("  <Chara>\r\n" ), return 1 );
	CallF(Write2File("    <ModelFolder>%s</ModelFolder>\r\n", modelfolder ), return 1 );
	CallF(Write2File("    <ModelFile>%s</ModelFile>\r\n", filename ), return 1 );
	CallF(Write2File("    <ModelMult>%f</ModelMult>\r\n", curmodel->GetLoadMult() ), return 1 );
	CallF(Write2File("    <ModelDisp>%d</ModelDisp>\r\n", (curmodel->GetModelDisp() ? 1 : 0)), return 1);
	CallF(Write2File("    <ObjBoundingBlockNum>%d</ObjBoundingBlockNum>\r\n", curmodel->GetObjBoundingBlockNum()), return 1);

	CallF(Write2File("    <RefPosMaxNum>%d</RefPosMaxNum>\r\n", curmodel->GetRefPosNum()), return 1);
	CallF(Write2File("    <RefPosDiffuseRateR>%f</RefPosDiffuseRateR>\r\n", curmodel->GetRefPosDiffuseRate().x), return 1);
	CallF(Write2File("    <RefPosDiffuseRateG>%f</RefPosDiffuseRateG>\r\n", curmodel->GetRefPosDiffuseRate().y), return 1);
	CallF(Write2File("    <RefPosDiffuseRateB>%f</RefPosDiffuseRateB>\r\n", curmodel->GetRefPosDiffuseRate().z), return 1);
	CallF(Write2File("    <RefPosDiffuseRateA>%f</RefPosDiffuseRateA>\r\n", curmodel->GetRefPosDiffuseRate().w), return 1);
	CallF(Write2File("    <RefPosCurrentDiffuseRateR>%f</RefPosCurrentDiffuseRateR>\r\n", curmodel->GetRefPosCurrentDiffuseRate().x), return 1);
	CallF(Write2File("    <RefPosCurrentDiffuseRateG>%f</RefPosCurrentDiffuseRateG>\r\n", curmodel->GetRefPosCurrentDiffuseRate().y), return 1);
	CallF(Write2File("    <RefPosCurrentDiffuseRateB>%f</RefPosCurrentDiffuseRateB>\r\n", curmodel->GetRefPosCurrentDiffuseRate().z), return 1);
	CallF(Write2File("    <RefPosCurrentDiffuseRateA>%f</RefPosCurrentDiffuseRateA>\r\n", curmodel->GetRefPosCurrentDiffuseRate().w), return 1);
	if (curmodel->GetRefPosRainbowMode()) {
		CallF(Write2File("    <RefPosRainbow>1</RefPosRainbow>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosRainbow>0</RefPosRainbow>\r\n"), return 1);
	}
	if (curmodel->GetRefPosRainbowInv()) {
		CallF(Write2File("    <RefPosRainbowInv>1</RefPosRainbowInv>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosRainbowInv>0</RefPosRainbowInv>\r\n"), return 1);
	}
	if (curmodel->GetRefPosRainbowTime()) {
		CallF(Write2File("    <RefPosRainbowTime>1</RefPosRainbowTime>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosRainbowTime>0</RefPosRainbowTime>\r\n"), return 1);
	}
	if (curmodel->GetRefPosSolidDisp()) {
		CallF(Write2File("    <RefPosSolidDisp>1</RefPosSolidDisp>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosSolidDisp>0</RefPosSolidDisp>\r\n"), return 1);
	}
	if (curmodel->GetRefPosLineDisp()) {
		CallF(Write2File("    <RefPosLineDisp>1</RefPosLineDisp>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosLineDisp>0</RefPosLineDisp>\r\n"), return 1);
	}
	if (curmodel->GetRefPosPointDisp()) {
		CallF(Write2File("    <RefPosPointDisp>1</RefPosPointDisp>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosPointDisp>0</RefPosPointDisp>\r\n"), return 1);
	}
	if (curmodel->GetMonoFlag()) {
		CallF(Write2File("    <MonoDisp>1</MonoDisp>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <MonoDisp>0</MonoDisp>\r\n"), return 1);
	}
	if (curmodel->GetRefPosParallaxEffect()) {
		CallF(Write2File("    <RefPosParallaxEffect>1</RefPosParallaxEffect>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosParallaxEffect>0</RefPosParallaxEffect>\r\n"), return 1);
	}
	CallF(Write2File("    <RefPosPointSize>%f</RefPosPointSize>\r\n", curmodel->GetRefPosPointSize()), return 1);
	CallF(Write2File("    <RefPosPower>%f</RefPosPower>\r\n", curmodel->GetRefPosPow()), return 1);
	CallF(Write2File("    <RefPosKind>%d</RefPosKind>\r\n", curmodel->GetRefPosTexKind()), return 1);
	CallF(Write2File("    <RefPosDec>%d</RefPosDec>\r\n", curmodel->GetRefPosDec()), return 1);
	if (curmodel->GetRefPosSkip()) {
		CallF(Write2File("    <RefPosFaceSkip>1</RefPosFaceSkip>\r\n"), return 1);
	}
	else {
		CallF(Write2File("    <RefPosFaceSkip>0</RefPosFaceSkip>\r\n"), return 1);
	}


	int refpostargetenable = curmodel->GetRefPosTargetEnable() ? 1 : 0;
	CallF(Write2File("    <RefPosTargetEnable>%d</RefPosTargetEnable>\r\n", refpostargetenable), return 1);
	if (curmodel->GetRefPosTargetModel() != nullptr) {
		WCHAR wfilename[MAX_PATH] = { 0L };
		wcscpy_s(wfilename, MAX_PATH, curmodel->GetRefPosTargetModel()->GetFileName());
		char mbfilename[MAX_PATH] = { 0 };
		WideCharToMultiByte(CP_ACP, 0, wfilename, -1, mbfilename, MAX_PATH, NULL, NULL);
		CallF(Write2File("    <RefPosTargetModel>%s</RefPosTargetModel>\r\n", mbfilename), return 1);

		if (curmodel->GetRefPosTargetBone() != nullptr) {
			CallF(Write2File("    <RefPosTargetBone>%s</RefPosTargetBone>\r\n",
				curmodel->GetRefPosTargetBone()->GetBoneName()), return 1);
		}
	}



	if (curmodel->GetGrassFlag() && srcgrasselem) {
		CallF(Write2File("    <GrassFlag>1</GrassFlag>\r\n"), return 1);

		ChaVector4 grassdiffuserate = curmodel->GetGrassDiffuseRate();
		CallF(Write2File("    <GrassDiffuseRateR>%f</GrassDiffuseRateR>\r\n", grassdiffuserate.x), return 1);
		CallF(Write2File("    <GrassDiffuseRateG>%f</GrassDiffuseRateG>\r\n", grassdiffuserate.y), return 1);
		CallF(Write2File("    <GrassDiffuseRateB>%f</GrassDiffuseRateB>\r\n", grassdiffuserate.z), return 1);
		CallF(Write2File("    <GrassDiffuseRateA>%f</GrassDiffuseRateA>\r\n", grassdiffuserate.w), return 1);

		ChaVector3 grassshapescale = curmodel->GetGrassShapeScale();
		CallF(Write2File("    <GrassShapeScaleX>%f</GrassShapeScaleX>\r\n", grassshapescale.x), return 1);
		CallF(Write2File("    <GrassShapeScaleY>%f</GrassShapeScaleY>\r\n", grassshapescale.y), return 1);
		CallF(Write2File("    <GrassShapeScaleZ>%f</GrassShapeScaleZ>\r\n", grassshapescale.z), return 1);

		float grassbendscale = curmodel->GetGrassBendScale();
		CallF(Write2File("    <GrassBendScale>%f</GrassBendScale>\r\n", grassbendscale), return 1);
	}
	else {
		CallF(Write2File("    <GrassFlag>0</GrassFlag>\r\n"), return 1);
	}

	if (curmodel->GetGrassFlag() && srcgrasselem) {
		int grassnum = srcgrasselem->GetGrassNum();
		int grassindex;
		for (grassindex = 0; grassindex < grassnum; grassindex++) {
			if (grassindex < GRASSINDEXMAX) {
				ChaMatrix grassmat = srcgrasselem->GetGrassMat(grassindex);
				CallF(Write2File("    <GrassMat>%f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f</GrassMat>\r\n",
					grassmat.data[MATI_11], grassmat.data[MATI_12], grassmat.data[MATI_13], grassmat.data[MATI_14],
					grassmat.data[MATI_21], grassmat.data[MATI_22], grassmat.data[MATI_23], grassmat.data[MATI_24],
					grassmat.data[MATI_31], grassmat.data[MATI_32], grassmat.data[MATI_33], grassmat.data[MATI_34],
					grassmat.data[MATI_41], grassmat.data[MATI_42], grassmat.data[MATI_43], grassmat.data[MATI_44]
				), return 1);
			}
		}
	}


	CallF(Write2File("    <ModelPositionX>%f</ModelPositionX>\r\n", curmodel->GetModelPosition().x), return 1);

	CallF(Write2File("    <ModelPositionY>%f</ModelPositionY>\r\n", curmodel->GetModelPosition().y), return 1);
	CallF(Write2File("    <ModelPositionZ>%f</ModelPositionZ>\r\n", curmodel->GetModelPosition().z), return 1);

	CallF(Write2File("    <ModelRotationX>%f</ModelRotationX>\r\n", curmodel->GetModelRotation().x), return 1);
	CallF(Write2File("    <ModelRotationY>%f</ModelRotationY>\r\n", curmodel->GetModelRotation().y), return 1);
	CallF(Write2File("    <ModelRotationZ>%f</ModelRotationZ>\r\n", curmodel->GetModelRotation().z), return 1);

	ChaVector4 materialdisprate = curmodel->GetMaterialDispRate();
	CallF(Write2File("    <DiffuseDispRate>%f</DiffuseDispRate>\r\n", materialdisprate.x), return 1);
	CallF(Write2File("    <SpecularDispRate>%f</SpecularDispRate>\r\n", materialdisprate.y), return 1);
	CallF(Write2File("    <EmissiveDispRate>%f</EmissiveDispRate>\r\n", materialdisprate.z), return 1);
	CallF(Write2File("    <AmbientDispRate>%f</AmbientDispRate>\r\n", materialdisprate.w), return 1);

	//2023/07/21
	CallF(Write2File("    <CustomIKStopName>1</CustomIKStopName>\r\n"), return 1);
	int ikstopsize = curmodel->GetIKStopNameSize();
	int ikstopno;
	for (ikstopno = 0; ikstopno < ikstopsize; ikstopno++) {
		int errorno = 0;
		string stopname = curmodel->GetIKStopName(ikstopno, &errorno);
		if (errorno == 0) {
			CallF(Write2File("    <IKStopName>%s</IKStopName>\r\n", stopname.c_str()), return 1);
		}
	}

	//2023/09/25
	int laternum = curmodel->GetLaterTransparentNum();
	int laterno;
	for (laterno = 0; laterno < laternum; laterno++) {
		string latertexname = curmodel->GetLaterTransparent(laterno);
		CallF(Write2File("    <LaterTransparent>%s</LaterTransparent>\r\n", latertexname.c_str()), return 1);
	}



	CallF( Write2File( "    <RGDMORPH>%d</RGDMORPH>\r\n", curmodel->GetRgdMorphIndex() ), return 1 );

	CallF( Write2File( "    <CURRE>%d</CURRE>\r\n", curmodel->GetCurReIndex() ), return 1 );
	CallF( Write2File( "    <RGD>%d</RGD>\r\n", curmodel->GetRgdIndex() ), return 1 );

	int refnum = curmodel->GetRigidElemInfoSize();
	CallF( Write2File( "    <RefNum>%d</RefNum>\r\n", refnum ), return 1 );
	int refno;
	for( refno = 0; refno < refnum; refno++ ){
		REINFO currei = curmodel->GetRigidElemInfo( refno );
		CallF( Write2File( "    <RefFile>%s</RefFile>\r\n", currei.filename ), return 1 );
	}

	int impnum = curmodel->GetImpInfoSize();
	CallF( Write2File( "    <ImpNum>%d</ImpNum>\r\n", impnum ), return 1 );
	int impno;
	for( impno = 0; impno < impnum; impno++ ){
		CallF( Write2File( "    <ImpFile>%s</ImpFile>\r\n", curmodel->GetImpInfo( impno ).c_str() ), return 1 );
	}

/***
	char mprojname[256];
	ZeroMemory( mprojname, sizeof( char ) * 256 );
	WideCharToMultiByte( CP_ACP, 0, projname, -1, mprojname, 256, NULL, NULL );

	char impname[MAX_PATH];
	ZeroMemory( impname, sizeof( char ) * MAX_PATH );
	sprintf_s( impname, MAX_PATH, "%s.imp", mprojname );
	if( curmodel->m_rgdindex >= 0 ){
		CallF( Write2File( "    <ImpFile>%s</ImpFile>\r\n", impname ), return 1 );
	}
***/
//////////////

	WCHAR charafolder[MAX_PATH] = {0L};
	swprintf_s( charafolder, MAX_PATH, L"%s\\%s", m_newdirname, curmodel->GetModelFolder() );
	DWORD fattr;
	fattr = GetFileAttributes( charafolder );
	if( (fattr == -1) || ((fattr & FILE_ATTRIBUTE_DIRECTORY) == 0) ){
		int bret;
		bret = CreateDirectory( charafolder, NULL );
		if( bret == 0 ){
			::MessageBox(NULL, L"ディレクトリの作成に失敗しました。\n書き込み禁止ディレクトリの可能性があります。\n保存場所を変えて再試行してみてください。", L"エラー", MB_OK);
			_ASSERT( 0 );
			return 1;
		}
	}


	SYSTEMTIME localtime;
	GetLocalTime(&localtime);
	char fbxdate[MAX_PATH] = { 0L };
	sprintf_s(fbxdate, MAX_PATH, "CommentForEGP_%04u%02u%02u%02u%02u%02u",
		localtime.wYear, localtime.wMonth, localtime.wDay, localtime.wHour, localtime.wMinute, localtime.wSecond);


	WCHAR wcfbxfilename[MAX_PATH] = { 0L };//WCHAR
	char fbxpath[MAX_PATH] = { 0 };//UTF-8
	swprintf_s(wcfbxfilename, MAX_PATH, L"%s\\%s", charafolder, curmodel->GetFileName());
	WideCharToMultiByte(CP_UTF8, 0, wcfbxfilename, -1, fbxpath, MAX_PATH, NULL, NULL);
	int ret1 = WriteFBXFile(limitdegflag, curmodel->GetFBXSDK(), curmodel, fbxpath, fbxdate);
	if (ret1) {
		_ASSERT(!ret1);
		return 1;
	}
	
	unordered_map<CModel*, CFrameCopyDlg*>::iterator itrselbonedlg;
	itrselbonedlg = srcselbonedlgmap.find(curmodel);
	if (itrselbonedlg != srcselbonedlgmap.end()) {
		CFrameCopyDlg* framecopydlg = itrselbonedlg->second;
		if (framecopydlg) {
			WCHAR tboname[MAX_PATH] = { 0L };
			swprintf_s(tboname, MAX_PATH, L"%s\\%s.tbo", charafolder, curmodel->GetFileName());
			int result = framecopydlg->SaveWithProjectFile(tboname);
			_ASSERT(result == 0);
		}
	}


	if (curmodel->GetOldAxisFlagAtLoading() == 0){
		WCHAR lmtname[MAX_PATH] = { 0L };
		swprintf_s(lmtname, MAX_PATH, L"%s\\%s.lmt", charafolder, curmodel->GetFileName());
		CLmtFile lmtfile;
		lmtfile.WriteLmtFile(lmtname, curmodel, fbxdate);


		WCHAR rigname[MAX_PATH] = { 0L };
		swprintf_s(rigname, MAX_PATH, L"%s\\%s.rig", charafolder, curmodel->GetFileName());
		CRigFile rigfile;
		rigfile.WriteRigFile(rigname, curmodel);
	}


	{
		WCHAR wfilename[MAX_PATH] = { 0L };
		ZeroMemory(wfilename, sizeof(WCHAR) * 256);
		swprintf_s(wfilename, 256, L"%s.stf", curmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s", charafolder, wfilename);

		CShaderTypeFile stfile;
		CallF(stfile.WriteShaderTypeFile(pathname, curmodel), return 1);
	}


	/***
	//mqoファイルの場合のテクスチャ
	unordered_map<int, CMQOMaterial*>::iterator itrmat;
	for( itrmat = curmodel->m_material.begin(); itrmat != curmodel->m_material.end(); itrmat++ ){
		CMQOMaterial* curmqomat = itrmat->second;
		if( curmqomat && curmqomat->tex[0] && (curmqomat->m_texid >= 0) ){
			WCHAR wtex[256] = {0L};
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, curmqomat->tex, 256, wtex, 256 );
			swprintf_s( srcpath, MAX_PATH, L"%s\\%s", curmodel->m_dirname, wtex );
			swprintf_s( dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex );

			int chksame = wcscmp( curmodel->m_dirname, charafolder );
			if( chksame != 0 ){
				bcancel = FALSE;
				bret = CopyFileEx( srcpath, dstpath, NULL, NULL, &bcancel, 0 );
				if( bret == 0 ){
					_ASSERT( 0 );
					return 1;
				}
			}
		}
	}
	***/
	
	{
		BOOL bret;
		BOOL bcancel;
		WCHAR srcpath[MAX_PATH] = { 0L };
		WCHAR dstpath[MAX_PATH] = { 0L };
		//################################
		//FBXファイルの場合のテクスチャ
		//################################


		int materialnum = curmodel->GetMQOMaterialSize();
		int matindex;
		for (matindex = 0; matindex < materialnum; matindex++) {
			CMQOMaterial* curmqomat = curmodel->GetMQOMaterialByIndex(matindex);
			if (curmqomat) {
				if (*(curmqomat->GetAlbedoTex()) && (curmqomat->GetAlbedoTexID() >= 0)) {
					WCHAR wtex[256] = { 0L };
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, curmqomat->GetAlbedoTex(), 256, wtex, 256);
					swprintf_s(srcpath, MAX_PATH, L"%s\\%s", curmodel->GetDirName(), wtex);
					swprintf_s(dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex);

					int chksame = wcscmp(curmodel->GetDirName(), charafolder);
					if (chksame != 0) {
						bcancel = FALSE;
						bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
						if (bret == 0) {
							_ASSERT(0);
							//return 1;
						}
					}
				}
				else if (*(curmqomat->GetTex())) {
					WCHAR wtex[256] = { 0L };
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, curmqomat->GetTex(), 256, wtex, 256);
					swprintf_s(srcpath, MAX_PATH, L"%s\\%s", curmodel->GetDirName(), wtex);
					swprintf_s(dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex);

					int chksame = wcscmp(curmodel->GetDirName(), charafolder);
					if (chksame != 0) {
						bcancel = FALSE;
						bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
						if (bret == 0) {
							_ASSERT(0);
							//return 1;
						}
					}
				}

				if (*(curmqomat->GetNormalTex()) && (curmqomat->GetNormalTexID() >= 0)) {
					WCHAR wtex[256] = { 0L };
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, curmqomat->GetNormalTex(), 256, wtex, 256);
					swprintf_s(srcpath, MAX_PATH, L"%s\\%s", curmodel->GetDirName(), wtex);
					swprintf_s(dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex);

					int chksame = wcscmp(curmodel->GetDirName(), charafolder);
					if (chksame != 0) {
						bcancel = FALSE;
						bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
						if (bret == 0) {
							_ASSERT(0);
							//return 1;
						}
					}
				}

				if (*(curmqomat->GetMetalTex()) && (curmqomat->GetMetalTexID() >= 0)) {
					WCHAR wtex[256] = { 0L };
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, curmqomat->GetMetalTex(), 256, wtex, 256);
					swprintf_s(srcpath, MAX_PATH, L"%s\\%s", curmodel->GetDirName(), wtex);
					swprintf_s(dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex);

					int chksame = wcscmp(curmodel->GetDirName(), charafolder);
					if (chksame != 0) {
						bcancel = FALSE;
						bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
						if (bret == 0) {
							_ASSERT(0);
							//return 1;
						}
					}
				}

				if (*(curmqomat->GetEmissiveTex()) && (curmqomat->GetEmissiveTexID() >= 0)) {
					WCHAR wtex[256] = { 0L };
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, curmqomat->GetEmissiveTex(), 256, wtex, 256);
					swprintf_s(srcpath, MAX_PATH, L"%s\\%s", curmodel->GetDirName(), wtex);
					swprintf_s(dstpath, MAX_PATH, L"%s\\%s", charafolder, wtex);

					int chksame = wcscmp(curmodel->GetDirName(), charafolder);
					if (chksame != 0) {
						bcancel = FALSE;
						bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
						if (bret == 0) {
							_ASSERT(0);
							//return 1;
						}
					}
				}

			}
		}
	}

	{
		//VRM1.0からembed textureオプションでコンバートしたfbxの場合
		//(fbxname).fbm/*.vrmファイルをコピーする
		CGltfLoader* gltfloader = curmodel->GetGltfLoader();
		if (gltfloader && gltfloader->GetVrmName() && (*(gltfloader->GetVrmName()) != 0L)) {
			WCHAR fbmname[MAX_PATH] = { 0L };
			wcscpy_s(fbmname, MAX_PATH, curmodel->GetFileName());
			int fbmnameleng = (int)wcslen(fbmname);
			if ((fbmnameleng >= 5) && (fbmnameleng < MAX_PATH)) {
				fbmname[fbmnameleng - 1] = TEXT('m');//.fbxを.fbmに加工
			}

			//(fbxname).fbmフォルダが無ければ作成
			WCHAR fbmfolder[MAX_PATH] = { 0L };
			swprintf_s(fbmfolder, MAX_PATH, L"%s\\%s\\%s", m_newdirname, curmodel->GetModelFolder(), fbmname);
			DWORD fattr2;
			fattr2 = GetFileAttributes(fbmfolder);
			if ((fattr2 == -1) || ((fattr2 & FILE_ATTRIBUTE_DIRECTORY) == 0)) {
				int bret2;
				bret2 = CreateDirectory(fbmfolder, NULL);
				if (bret2 == 0) {
					::MessageBox(NULL, L"ディレクトリの作成に失敗しました。\n書き込み禁止ディレクトリの可能性があります。\n保存場所を変えて再試行してみてください。", L"エラー", MB_OK);
					_ASSERT(0);
					return 1;
				}
			}

			BOOL bret;
			BOOL bcancel;
			WCHAR srcpath[MAX_PATH] = { 0L };
			WCHAR dstpath[MAX_PATH] = { 0L };

			wcscpy_s(srcpath, MAX_PATH, gltfloader->GetVrmPath());
			swprintf_s(dstpath, MAX_PATH, L"%s\\%s", fbmfolder, gltfloader->GetVrmName());

			int chksame = wcscmp(srcpath, dstpath);
			if (chksame != 0) {
				bcancel = FALSE;
				bret = CopyFileEx(srcpath, dstpath, NULL, NULL, &bcancel, 0);
				if (bret == 0) {
					_ASSERT(0);
					//return 1;
				}
			}
		}
	}


	{
		WCHAR wfilename[MAX_PATH] = { 0L };
		ZeroMemory(wfilename, sizeof(WCHAR) * 256);
		swprintf_s(wfilename, 256, L"%s.dig", curmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s", charafolder, wfilename);

		CDispGroupFile digfile;
		CallF(digfile.WriteDispGroupFile(pathname, curmodel), return 1);
	}

	{
		WCHAR wfilename[MAX_PATH] = { 0L };
		ZeroMemory(wfilename, sizeof(WCHAR) * 256);
		swprintf_s(wfilename, 256, L"%s.moa", curmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s", charafolder, wfilename);

		CMAFile moafile;
		//2025/02/23
		//MAO未設定でここが呼び出された場合、IdlingMotionが無いのでエラー終了する
		//MOA未設定は通常使用で有り得る
		//よってMOAファイル書き出し失敗時にはreturn 1しないで処理を続けるように.
		//CallF(moafile.SaveMAFile(pathname, curmodel, g_mainhwnd, 1), return 1);
		int resultmafile = moafile.SaveMAFile(pathname, curmodel, g_mainhwnd, 1);
		if (resultmafile != 0) {
			int dbgflag1 = 1;
		}
	}


	int savecurreindex = curmodel->GetCurReIndex();
	for( refno = 0; refno < refnum; refno++ ){
		REINFO currei = curmodel->GetRigidElemInfo( refno );
		WCHAR wfilename[MAX_PATH] = {0L};
		ZeroMemory( wfilename, sizeof( WCHAR ) * 256 );
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, currei.filename, MAX_PATH, wfilename, MAX_PATH );

		WCHAR wrefname[MAX_PATH] = {0L};
		swprintf_s( wrefname, MAX_PATH, L"%s\\%s", charafolder, wfilename );
		CallF( curmodel->SetCurrentRigidElem( refno ), return 1 );

		CRigidElemFile refile;
		CallF( refile.WriteRigidElemFile( wrefname, curmodel, refno ), return 1 );

	}
	CallF( curmodel->SetCurrentRigidElem( savecurreindex ), return 1 );


	for( impno = 0; impno < impnum; impno++ ){
		WCHAR wfilename[MAX_PATH] = {0L};
		ZeroMemory( wfilename, sizeof( WCHAR ) * 256 );
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, curmodel->GetImpInfo( impno ).c_str(), -1, wfilename, MAX_PATH );

		WCHAR wimpname[MAX_PATH] = {0L};
		swprintf_s( wimpname, MAX_PATH, L"%s\\%s", charafolder, wfilename );

		CImpFile impfile;
		CallF( impfile.WriteImpFile( wimpname, curmodel ), return 1 );
	}




	CallF( Write2File( "  </Chara>\r\n" ), return 1 );


	return 0;
}

int CChaFile::LoadChaFile(bool limitdegflag, WCHAR* strpath, 
	CFootRigDlg* srcfootrigdlg,
	CModel* (*srcfbxfunc)( bool callfromcha, bool dorefreshtl, int skipdefref, int inittimelineflag, 
		std::vector<std::string> ikstopname, bool srcgrassflag, int setobjboundingblocknum, int srcrefposmaxnum),
	int (*srcReffunc)(), int (*srcImpFunc)(), int (*srcGcoFunc)(), int (*srcGrassFunc)(WCHAR* srcpath),
	int (*srcReMenu)( int selindex1, int callbymenu1 ), 
	int (*srcRgdMenu)( int selindex2, int callbymenu2 ), 
	int (*srcMorphMenu)( int selindex3 ), int (*srcImpMenu)( int selindex4 ),
	std::vector<CGrassElem*>& dstgrasselemvec,
	DOLLYELEM2* dstcameraonload, CAMERADISTPARAMS* dstdistparams)
{
	m_mode = XMLIO_LOAD;
	m_FbxFunc = srcfbxfunc;
	m_RefFunc = srcReffunc;
	m_ImpFunc = srcImpFunc;
	m_GcoFunc = srcGcoFunc;
	m_GrassFunc = srcGrassFunc;
	m_ReMenu = srcReMenu;
	m_RgdMenu = srcRgdMenu;
	m_MorphMenu = srcMorphMenu;
	m_ImpMenu = srcImpMenu;

	m_footrigdlg = srcfootrigdlg;

	if (!strpath || !srcfootrigdlg ||
		!srcfbxfunc || !srcReffunc || !srcImpFunc || !srcGcoFunc ||
		!srcReMenu || !srcRgdMenu || !srcMorphMenu || !srcImpMenu ||
		!dstcameraonload || !dstdistparams) {
		_ASSERT(0);
		return 1;
	}

	WCHAR grassfilepath[MAX_PATH] = { 0L };
	wcscpy_s(grassfilepath, MAX_PATH, strpath);
	WCHAR* pext1 = wcsrchr(grassfilepath, L'.');
	if (pext1 != nullptr) {
		*pext1 = 0L;
		wcscat_s(grassfilepath, L".gra");
	}
	else {
		grassfilepath[0] = 0L;
	}

	wcscpy_s( m_wloaddir, MAX_PATH, strpath );
	WCHAR* lasten;
	lasten = wcsrchr( m_wloaddir, TEXT('\\') );
	if( !lasten ){
		_ASSERT( 0 );
		return 1;
	}
	*lasten = 0L;




	m_hfile = CreateFile( strpath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
		FILE_FLAG_SEQUENTIAL_SCAN, NULL );
	if( m_hfile == INVALID_HANDLE_VALUE ){
		_ASSERT( 0 );
		return 1;
	}	

	CallF( SetBuffer(), return 1 );

	int posstep = 0;
	XMLIOBUF projinfobuf;
	ZeroMemory( &projinfobuf, sizeof( XMLIOBUF ) );
	CallF( SetXmlIOBuf( &m_xmliobuf, "<ProjectInfo>", "</ProjectInfo>", &projinfobuf ), return 1 );
	int charanum = 0;
	CallF( ReadProjectInfo( &projinfobuf, &charanum ), return 1 );

	//m_xmliobuf.pos = 0;
	//m_motspeed = 1.0f;
	//Read_Float( &m_xmliobuf, "<MotSpeed>", "</MotSpeed>", &m_motspeed );


	m_xmliobuf.pos = 0;
	XMLIOBUF gcobuf;
	ZeroMemory( &gcobuf, sizeof( XMLIOBUF ) );
	CallF( SetXmlIOBuf( &m_xmliobuf, "<GcoFile>", "</GcoFile>", &gcobuf, 0 ), return 1 );
	char gcofile[MAX_PATH] = {0};
	CallF( Read_Str( &gcobuf, "<GcoFile>", "</GcoFile>", gcofile, MAX_PATH ), return 1 );

	WCHAR wmodelfolder[MAX_PATH] = {0L};
	WCHAR wfilename[MAX_PATH] = {0L};
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, gcofile, MAX_PATH, wfilename, MAX_PATH );
	swprintf_s( g_tmpmqopath, MULTIPATH, L"%s\\%s", m_wloaddir, wfilename );
	int chkret;
	chkret = (this->m_GcoFunc)();
	if ((chkret != 0) && (chkret != 2)) {
		_ASSERT(0);
		return 1;
	}


	int result = 0;
	int tempupdatethreads = 2;
	result = Read_Int(&m_xmliobuf, "<UpdateThreads>", "</UpdateThreads>", &tempupdatethreads);
	if (result == 0) {
		g_UpdateMatrixThreads = tempupdatethreads;
	}
	int tempbtthreads = 8;
	result = Read_Int(&m_xmliobuf, "<BtThreads>", "</BtThreads>", &tempbtthreads);
	if (result == 0) {
		g_BtThreads = tempbtthreads;
	}

	int tempbonemarkdisp = 1;
	result = Read_Int(&m_xmliobuf, "<BoneMarkDisp>", "</BoneMarkDisp>", &tempbonemarkdisp);
	if (result == 0) {
		g_bonemarkflag = tempbonemarkdisp;
	}

	int temprigidmarkdisp = 1;
	result = Read_Int(&m_xmliobuf, "<RigidMarkDisp>", "</RigidMarkDisp>", &temprigidmarkdisp);
	if (result == 0) {
		g_rigidmarkflag = temprigidmarkdisp;
	}

	int tempselectmodel = -1;
	result = Read_Int(&m_xmliobuf, "<SelectModel>", "</SelectModel>", &tempselectmodel);
	if (result == 0) {
		g_curmodelmenuindex_load = tempselectmodel;
	}

	bool getfov = false;
	float tempfovy = 45.0f;
	result = Read_Float(&m_xmliobuf, "<ProjFov>", "</ProjFov>", &tempfovy);
	if (result == 0) {
		//g_fovy = tempfovy * (float)PI / 180.0f;
		getfov = true;//ReadCharaより後でセット
	}

	bool getnear = false;
	float tempnear = 1.0f;
	result = Read_Float(&m_xmliobuf, "<ProjNear>", "</ProjNear>", &tempnear);
	if (result == 0) {
		//g_projnear = tempnear;
		getnear = true;//ReadCharaより後でセット
	}
	bool getfar = false;
	float tempfar = 3000.0f;
	result = Read_Float(&m_xmliobuf, "<ProjFar>", "</ProjFar>", &tempfar);
	if (result == 0) {
		//g_projfar = tempfar;
		getfar = true;//ReadCharaより後でセット
	}
	bool getpickdist = false;
	float temppickdist = (float)g_pickdistrate;
	result = Read_Float(&m_xmliobuf, "<PickDistRate>", "</PickDistRate>", &temppickdist);
	if (result == 0) {
		//g_projnear = tempnear;
		getpickdist = true;//ReadCharaより後でセット
	}


	bool geteditrate = false;
	float tempeditrate = (float)g_physicsmvrate;
	result = Read_Float(&m_xmliobuf, "<EditRate>", "</EditRate>", &tempeditrate);
	if (result == 0) {
		geteditrate = true;//ReadCharaより後でセット
	}
	bool getplayingspeed = false;
	float tempplayingspeed = (float)g_dspeed;
	result = Read_Float(&m_xmliobuf, "<PlayingSpeed>", "</PlayingSpeed>", &tempplayingspeed);
	if (result == 0) {
		getplayingspeed = true;//ReadCharaより後でセット
	}
	bool getlimitscale = false;
	float templimitscale = (float)g_physicalLimitScale;
	result = Read_Float(&m_xmliobuf, "<PhysicalLimitScale>", "</PhysicalLimitScale>", &templimitscale);
	if (result == 0) {
		getlimitscale = true;//ReadCharaより後でセット
	}
	bool getmovablerate = false;
	int tempmovablerate = g_physicalMovableRate;
	result = Read_Int(&m_xmliobuf, "<BtMovableRate>", "</BtMovableRate>", &tempmovablerate);//2024/05/02
	if (result == 0) {
		getmovablerate = true;//ReadCharaより後でセット
	}
	bool getveloscale = false;
	float tempveloscale = (float)g_physicalVeloScale;
	result = Read_Float(&m_xmliobuf, "<BtVScaleOnLimitEul>", "</BtVScaleOnLimitEul>", &tempveloscale);
	if (result == 0) {
		getveloscale = true;//ReadCharaより後でセット
	}

	bool getcamerapos = false;
	ChaVector3 tempcamerapos = ChaVector3(0.0f, 0.0f, 0.0f);
	result = Read_Vec3(&m_xmliobuf, "<CameraPos>", "</CameraPos>", &tempcamerapos);
	if (result == 0) {
		getcamerapos = true;//ReadCharaより後でセット
	}
	bool getcameratarget = false;
	ChaVector3 tempcameratarget = ChaVector3(0.0f, 0.0f, 0.0f);
	result = Read_Vec3(&m_xmliobuf, "<CameraTarget>", "</CameraTarget>", &tempcameratarget);
	if (result == 0) {
		getcameratarget = true;//ReadCharaより後でセット
	}
	bool getcameraupvec = false;
	ChaVector3 tempcameraupvec = ChaVector3(0.0f, 1.0f, 0.0f);
	result = Read_Vec3(&m_xmliobuf, "<CameraUpVec>", "</CameraUpVec>", &tempcameraupvec);
	if (result == 0) {
		getcameraupvec = true;//ReadCharaより後でセット
	}
	bool getcameradist = false;
	float tempcameradist = (float)g_chacamera.GetCamDist();
	result = Read_Float(&m_xmliobuf, "<CameraDist>", "</CameraDist>", &tempcameradist);
	if (result == 0) {
		getcameradist = true;//ReadCharaより後でセット
	}


	bool getcameraalwayslock = false;
	int tempalwayslock = -1;
	result = Read_Int(&m_xmliobuf, "<CameraAlwaysLock>", "</CameraAlwaysLock>", &tempalwayslock);
	if (result == 0) {
		//g_chacamera.SetCamTargetFlag(tempalwayslock);
		getcameraalwayslock = true;
	}
	bool getcameramoveeye = false;
	int tempmoveeye = -1;
	result = Read_Int(&m_xmliobuf, "<CameraMoveEye>", "</CameraMoveEye>", &tempmoveeye);
	if (result == 0) {
		//g_chacamera.SetCamMoveEyePos(((tempmoveeye == 1) ? true : false));
		getcameramoveeye = true;
	}
	bool getcameraheightflag = false;
	int tempheightflag = -1;
	result = Read_Int(&m_xmliobuf, "<CameraControlHeight>", "</CameraControlHeight>", &tempheightflag);
	if (result == 0) {
		//g_chacamera.SetCameraHeightFlag(tempheightflag);
		getcameraheightflag = true;
	}
	bool getcameraheight = false;
	float tempcameraheight = (float)g_chacamera.GetCameraHeight();
	result = Read_Float(&m_xmliobuf, "<CameraHeight>", "</CameraHeight>", &tempcameraheight);
	if (result == 0) {
		getcameraheight = true;
	}
	bool getcameraspeed = false;
	float tempcameraspeed = (float)g_chacamera.GetCameraSpeed();
	result = Read_Float(&m_xmliobuf, "<CameraSpeed>", "</CameraSpeed>", &tempcameraspeed);
	if (result == 0) {
		getcameraspeed = true;
	}

	bool getcameragmodelfolder = false;
	char camgmodelfolder[MAX_PATH] = { 0 };
	result = Read_Str(&m_xmliobuf, "<CameraGModelFolder>", "</CameraGModelFolder>", camgmodelfolder, MAX_PATH);
	if (result == 0) {
		getcameragmodelfolder = true;
	}
	bool getcameragmodelname = false;
	char camgmodelname[MAX_PATH] = { 0 };
	result = Read_Str(&m_xmliobuf, "<CameraGModelName>", "</CameraGModelName>", camgmodelname, MAX_PATH);
	if (result == 0) {
		getcameragmodelname = true;
	}
	bool getcameraanimmode = false;
	int tempcameraanimmode = -1;
	result = Read_Int(&m_xmliobuf, "<CameraAnimMode>", "</CameraAnimMode>", &tempcameraanimmode);
	if (result == 0) {
		//g_chacamera.SetCamMoveEyePos(((tempmoveeye == 1) ? true : false));
		getcameraanimmode = true;
	}



	bool getakscale = false;
	float tempakscale = (float)g_akscale;
	result = Read_Float(&m_xmliobuf, "<AKScale>", "</AKScale>", &tempakscale);
	if (result == 0) {
		getakscale = true;//ReadCharaより後でセット
	}

	//bool getboneaxis = false;//getしなかった場合にもtempboneaxisをセットする
	int tempboneaxis = -1;//BoneAxisタグが無かった場合には-1をセットしてAdditiveIK.cppのPostOpenChaFile()に処理を委ねる
	result = Read_Int(&m_xmliobuf, "<BoneAxis>", "</BoneAxis>", &tempboneaxis);
	//if (result == 0) {
	//	getboneaxis = true;//ReadCharaより後でセット
	//}


	float templod = 0.01f;
	result = Read_Float(&m_xmliobuf, "<2L_LOD0>", "</2L_LOD0>", &templod);
	if (result == 0) {
		g_lodrate2L[CHKINVIEW_LOD0] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<2L_LOD1>", "</2L_LOD1>", &templod);
	if (result == 0) {
		g_lodrate2L[CHKINVIEW_LOD1] = templod;
	}

	result = Read_Float(&m_xmliobuf, "<3L_LOD0>", "</3L_LOD0>", &templod);
	if (result == 0) {
		g_lodrate3L[CHKINVIEW_LOD0] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<3L_LOD1>", "</3L_LOD1>", &templod);
	if (result == 0) {
		g_lodrate3L[CHKINVIEW_LOD1] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<3L_LOD2>", "</3L_LOD2>", &templod);
	if (result == 0) {
		g_lodrate3L[CHKINVIEW_LOD2] = templod;
	}

	result = Read_Float(&m_xmliobuf, "<4L_LOD0>", "</4L_LOD0>", &templod);
	if (result == 0) {
		g_lodrate4L[CHKINVIEW_LOD0] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<4L_LOD1>", "</4L_LOD1>", &templod);
	if (result == 0) {
		g_lodrate4L[CHKINVIEW_LOD1] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<4L_LOD2>", "</4L_LOD2>", &templod);
	if (result == 0) {
		g_lodrate4L[CHKINVIEW_LOD2] = templod;
	}
	result = Read_Float(&m_xmliobuf, "<4L_LOD2>", "</4L_LOD3>", &templod);
	if (result == 0) {
		g_lodrate4L[CHKINVIEW_LOD3] = templod;
	}

	int tempalloff = 0;
	result = Read_Int(&m_xmliobuf, "<IKStopAllOFF>", "</IKStopAllOFF>", &tempalloff);
	if (result == 0) {
		g_ikstop_alloff = (tempalloff == 1) ? true : false;
	}
	int temprefposinterval = 0;
	result = Read_Int(&m_xmliobuf, "<RefPosInterval>", "</RefPosInterval>", &temprefposinterval);
	if (result == 0) {
		g_RefPosRecordInterval = temprefposinterval;
	}



	int templightSlot = 0;
	result = Read_Int(&m_xmliobuf, "<LightSlot>", "</LightSlot>", &templightSlot);
	if ((result == 0) && (templightSlot >= 0) && (templightSlot < LIGHTSLOTNUM)) {
		g_lightSlot = templightSlot;
	}
	int tempshadowSlot = 0;
	result = Read_Int(&m_xmliobuf, "<ShadowSlot>", "</ShadowSlot>", &tempshadowSlot);
	if ((result == 0) && (tempshadowSlot >= 0) && (tempshadowSlot < SHADOWSLOTNUM)) {
		g_shadowmap_slotno = tempshadowSlot;
	}
	int tempskySlot = 0;
	result = Read_Int(&m_xmliobuf, "<SkySlot>", "</SkySlot>", &tempskySlot);
	if ((result == 0) && (tempskySlot >= 0) && (tempskySlot < SKYSLOTNUM)) {
		g_skyindex = tempskySlot;
	}
	int tempfogSlot = 0;
	result = Read_Int(&m_xmliobuf, "<FogSlot>", "</FogSlot>", &tempfogSlot);
	if ((result == 0) && (tempfogSlot >= 0) && (tempfogSlot < FOGSLOTNUM)) {
		g_fogindex = tempfogSlot;
	}
	int tempdofSlot = 0;
	result = Read_Int(&m_xmliobuf, "<DofSlot>", "</DofSlot>", &tempdofSlot);
	if ((result == 0) && (tempdofSlot >= 0) && (tempdofSlot < DOFSLOTNUM)) {
		g_dofindex = tempdofSlot;
	}




	m_xmliobuf.pos = 0;
	int characnt;
	for( characnt = 0; characnt < charanum; characnt++ ){
		XMLIOBUF charabuf;
		ZeroMemory( &charabuf, sizeof( XMLIOBUF ) );
		CallF( SetXmlIOBuf( &m_xmliobuf, "<Chara>", "</Chara>", &charabuf ), return 1 );
		CallF(ReadChara(limitdegflag, charanum, characnt, dstgrasselemvec, &charabuf), return 1 );
	}


	//ReadCharaより後でセット

	{//RefPosTarget
		std::map<CModel*, REFPOSTARGETELEM>::iterator itrrefpostarget;
		for (itrrefpostarget = m_refpostargetmap.begin(); itrrefpostarget != m_refpostargetmap.end(); itrrefpostarget++) {
			CModel* pmodel = itrrefpostarget->first;
			if (pmodel != nullptr) {
				pmodel->SetRefPosTargetModel(nullptr);
				pmodel->SetRefPosTargetBone(nullptr);

				REFPOSTARGETELEM elem;
				elem.Init();
				elem = itrrefpostarget->second;
				if (elem.getwmodelname == 0) {
					CModel* targetmodel = g_chascene->GetModel(elem.wmodelname);
					if (targetmodel != nullptr) {
						pmodel->SetRefPosTargetModel(targetmodel);

						CBone* targetbone = targetmodel->GetBoneByName(elem.bonename);
						if (targetbone != nullptr) {
							pmodel->SetRefPosTargetBone(targetbone);
						}
					}
				}
			}
		}
	}

	if (getfov) {
		g_chacamera.SetFovY(tempfovy * (float)(PI / 180.0));
	}
	if (getnear) {
		g_chacamera.SetProjNear(tempnear);
	}
	if (getfar) {
		g_chacamera.SetProjFar(tempfar);
	}
	if (getpickdist) {
		g_pickdistrate = (double)temppickdist;
	}
	if (geteditrate) {
		g_physicsmvrate = tempeditrate;
	}
	if (getplayingspeed) {
		g_dspeed = (double)tempplayingspeed;
	}
	if (getlimitscale) {
		g_physicalLimitScale = (double)templimitscale;
	}
	if (getmovablerate) {
		g_physicalMovableRate = tempmovablerate;//2024/05/02
	}
	if (getveloscale) {
		g_physicalVeloScale = (double)tempveloscale;//2024/05/04
	}

	if (getcamerapos && getcameratarget && getcameraupvec) {
		dstcameraonload->elem1.camerapos = tempcamerapos;
		dstcameraonload->elem1.cameratarget = tempcameratarget;
		dstcameraonload->upvec = tempcameraupvec;
		dstcameraonload->elem1.validflag = true;
		dstcameraonload->noupvecflag = false;
	}
	else {
		dstcameraonload->elem1.validflag = false;
	}

	if (getcameradist) {
		dstdistparams->cameradist = tempcameradist;
		//g_chacamera.SetCamDist(tempcameradist);
	}
	if (getcameraalwayslock) {
		dstdistparams->alwayslock = tempalwayslock;
		//g_chacamera.SetCamTargetFlag(tempalwayslock);
	}
	if (getcameramoveeye) {
		dstdistparams->moveeye = (tempmoveeye == 1);
		//g_chacamera.SetCamMoveEyePos(((tempmoveeye == 1) ? true : false));
	}
	if (getcameraheightflag) {
		dstdistparams->heightflag = tempheightflag;
		//g_chacamera.SetCameraHeightFlag(tempheightflag);
	}
	if (getcameraheight) {
		dstdistparams->height = tempcameraheight;
		//g_chacamera.SetCameraHeight(tempcameraheight);
	}
	if (getcameraspeed) {
		dstdistparams->speed = tempcameraspeed;
		//g_chacamera.SetCameraSpeed(tempcameraspeed);
	}

	dstdistparams->gmodel = nullptr;
	if (getcameragmodelname && getcameragmodelfolder) {
		if (g_chascene) {
			CModel* camg = g_chascene->GetModel(camgmodelfolder, camgmodelname);
			if (camg != nullptr) {
				dstdistparams->gmodel = camg;
				//g_chacamera.SetCameraGModel(camg);
			}
		}
	}
	if (getcameraanimmode) {
		dstdistparams->cameraanimmode = tempcameraanimmode;
	}
	else {
		dstdistparams->cameraanimmode = -1;//未設定
	}



	if (getakscale) {
		g_akscale = tempakscale;
	}

	//BoneAxisタグが無かった場合にもtempboneaxis(-1)をセットしてAdditiveIK.cppのPostOpenChaFile()に処理を委ねる
	g_boneaxis = tempboneaxis;


	m_xmliobuf.pos = 0;
	XMLIOBUF wallbuf;
	ZeroMemory(&wallbuf, sizeof(XMLIOBUF));
	int chkret2;
	chkret2 = SetXmlIOBuf(&m_xmliobuf, "<Wall>", "</Wall>", &wallbuf);
	if (chkret2 == 0) {
		CallF(ReadWall(&wallbuf), return 2);
	}




	int chkret3;
	chkret3 = (this->m_GrassFunc)(grassfilepath);
	if ((chkret3 != 0) && (chkret3 != 2)) {
		_ASSERT(0);
		return 1;
	}


	return 0;
}

/***
int CChaFile::CheckFileVersion( XMLIOBUF* xmlbuf )
{
	char kind[256];
	char version[256];
	char type[256];
	ZeroMemory( kind, sizeof( char ) * 256 );
	ZeroMemory( version, sizeof( char ) * 256 );
	ZeroMemory( type, sizeof( char ) * 256 );

	CallF( Read_Str( xmlbuf, "<kind>", "</kind>", kind, 256 ), return 1 );
	CallF( Read_Str( xmlbuf, "<version>", "</version>", version, 256 ), return 1 );
	CallF( Read_Str( xmlbuf, "<type>", "</type>", type, 256 ), return 1 );

	int cmpkind, cmpversion, cmptype;
	cmpkind = strcmp( kind, "OpenRDBProjectFile" );
	cmpversion = strcmp( version, "1001" );
	cmptype = strcmp( type, "0" );

	if( (cmpkind == 0) && (cmpversion == 0) && (cmptype == 0) ){
		return 0;
	}else{
		_ASSERT( 0 );
		return 1;
	}

	return 0;
}
***/
int CChaFile::ReadProjectInfo( XMLIOBUF* xmlbuf, int* charanumptr )
{
	CallF( Read_Int( xmlbuf, "<CharaNum>", "</CharaNum>", charanumptr ), return 1 );

	return 0;
}
int CChaFile::ReadChara(bool limitdegflag, int charanum, int characnt, 
	std::vector<CGrassElem*>& dstgrasselemvec, XMLIOBUF* xmlbuf)
{
/***
	CallF( Write2File( "  <Chara>\r\n" ), return 1 );
	CallF( Write2File( "    <ModelFolder>%s</ModelFolder>\r\n", modelfolder ), return 1 );
	CallF( Write2File( "    <ModelFile>%s</ModelFile>\r\n", filename ), return 1 );
	CallF( Write2File( "    <ModelMult>%f</ModelMult>\r\n", curmodel->m_loadmult ), return 1 );
	int refnum = curmodel->m_rigideleminfo.size();
	CallF( Write2File( "    <RefNum>%d</RefNum>\r\n", refnum ), return 1 );
	int refno;
	for( refno = 0; refno < refnum; refno++ ){
		REINFO currei = curmodel->m_rigideleminfo[ refno ];
		CallF( Write2File( "    <RefFile>%s</RefFile>\r\n", currei.filename ), return 1 );
	}

	char mprojname[256];
	ZeroMemory( mprojname, sizeof( char ) * 256 );
	WideCharToMultiByte( CP_ACP, 0, projname, -1, mprojname, 256, NULL, NULL );

	char impname[MAX_PATH];
	ZeroMemory( impname, sizeof( char ) * MAX_PATH );
	sprintf_s( impname, MAX_PATH, "%s.imp", mprojname );
	if( curmodel->m_rgdindex >= 0 ){
		CallF( Write2File( "    <ImpFile>%s</ImpFile>\r\n", impname ), return 1 );
	}
	CallF( Write2File( "  </Chara>\r\n" ), return 1 );
***/

	char modelfolder[MAX_PATH] = {0};
	char filename[MAX_PATH] = {0};
	float modelmult = 1.0f;

	int getmodeldisp = 0;
	int modeldisp = 1;
	
	int getobjboundingblocknum = 0;
	int objboundingblocknum = 40;

	int getrefposmaxnum = 0;
	int refposmaxnum = 1;
	int getrefposdiffuseR = 0;
	float refposdiffuseR = 1.0f;
	int getrefposdiffuseG = 0;
	float refposdiffuseG = 1.0f;
	int getrefposdiffuseB = 0;
	float refposdiffuseB = 1.0f;
	int getrefposdiffuseA = 0;
	float refposdiffuseA = 1.0f;
	int getrefposCurrentDiffuseR = 0;
	float refposCurrentDiffuseR = 1.0f;
	int getrefposCurrentDiffuseG = 0;
	float refposCurrentDiffuseG = 1.0f;
	int getrefposCurrentDiffuseB = 0;
	float refposCurrentDiffuseB = 1.0f;
	int getrefposCurrentDiffuseA = 0;
	float refposCurrentDiffuseA = 1.0f;
	int getrefposrainbow = 0;
	int refposrainbow = 0;
	int getrefposrainbowInv = 0;
	int refposrainbowInv = 0;
	int getrefposrainbowTime = 0;
	int refposrainbowTime = 0;
	int getrefposSolidDisp = 0;
	int refposSolidDisp = 0;
	int getrefposLineDisp = 0;
	int refposLineDisp = 0;
	int getrefposPointDisp = 0;
	int refposPointDisp = 0;
	int getmonoDisp = 0;
	int monoDisp = 0;
	int getparallaxeffect = 0;
	int parallaxeffect = 0;
	int getrefposPointSize = 0;
	float refposPointSize = 1.0f;
	int getrefposPower = 0;
	float refposPower = 0.5f;
	int getrefposDec = 0;
	int refposDec = 25;
	int getrefposSkip = 0;
	int refposSkip = 0;
	int getrefposKind = 0;
	int refposKind = POINTSPRITE_1234;

	int getgrassdiffuseR = 0;
	float grassdiffuseR = 1.0f;
	int getgrassdiffuseG = 0;
	float grassdiffuseG = 1.0f;
	int getgrassdiffuseB = 0;
	float grassdiffuseB = 1.0f;
	int getgrassdiffuseA = 0;
	float grassdiffuseA = 1.0f;
	int getgrassshapescaleX = 0;
	float grassshapescaleX = 1.0f;
	int getgrassshapescaleY = 0;
	float grassshapescaleY = 1.0f;
	int getgrassshapescaleZ = 0;
	float grassshapescaleZ = 1.0f;
	int getgrassbendscale = 0;
	float grassbendscale = 1.0f;

	int getrefpostargetenable = 0;
	int refpostargetenable = 0;
	int getrefpostargetmodel = 0;
	char refpostargetmodelname[MAX_PATH] = { 0 };
	int getrefpostargetbone = 0;
	char refpostargetbonename[MAX_PATH] = { 0 };

	int refnum = 0;
	int impnum = 0;
	int curre = 0;
	int rgd = 0;
	int morphindex = -1;

	float posx = 0.0f;
	float posy = 0.0f;
	float posz = 0.0f;

	float rotx = 0.0f;
	float roty = 0.0f;
	float rotz = 0.0f;

	CallF( Read_Str( xmlbuf, "<ModelFolder>", "</ModelFolder>", modelfolder, MAX_PATH ), return 1 );
	CallF( Read_Str( xmlbuf, "<ModelFile>", "</ModelFile>", filename, MAX_PATH ), return 1 );

	CallF(Read_Float(xmlbuf, "<ModelMult>", "</ModelMult>", &modelmult), return 1);
	getmodeldisp = Read_Int(xmlbuf, "<ModelDisp>", "</ModelDisp>", &modeldisp);

	getobjboundingblocknum = Read_Int(xmlbuf, "<ObjBoundingBlockNum>", "</ObjBoundingBlockNum>", &objboundingblocknum);

	getrefposmaxnum = Read_Int(xmlbuf, "<RefPosMaxNum>", "</RefPosMaxNum>", &refposmaxnum);
	getrefposdiffuseR = Read_Float(xmlbuf, "<RefPosDiffuseRateR>", "</RefPosDiffuseRateR>", &refposdiffuseR);
	getrefposdiffuseG = Read_Float(xmlbuf, "<RefPosDiffuseRateG>", "</RefPosDiffuseRateG>", &refposdiffuseG);
	getrefposdiffuseB = Read_Float(xmlbuf, "<RefPosDiffuseRateB>", "</RefPosDiffuseRateB>", &refposdiffuseB);
	getrefposdiffuseA = Read_Float(xmlbuf, "<RefPosDiffuseRateA>", "</RefPosDiffuseRateA>", &refposdiffuseA);
	getrefposCurrentDiffuseR = Read_Float(xmlbuf, "<RefPosCurrentDiffuseRateR>", "</RefPosCurrentDiffuseRateR>", &refposCurrentDiffuseR);
	getrefposCurrentDiffuseG = Read_Float(xmlbuf, "<RefPosCurrentDiffuseRateG>", "</RefPosCurrentDiffuseRateG>", &refposCurrentDiffuseG);
	getrefposCurrentDiffuseB = Read_Float(xmlbuf, "<RefPosCurrentDiffuseRateB>", "</RefPosCurrentDiffuseRateB>", &refposCurrentDiffuseB);
	getrefposCurrentDiffuseA = Read_Float(xmlbuf, "<RefPosCurrentDiffuseRateA>", "</RefPosCurrentDiffuseRateA>", &refposCurrentDiffuseA);
	getrefposrainbow = Read_Int(xmlbuf, "<RefPosRainbow>", "</RefPosRainbow>", &refposrainbow);
	getrefposrainbowInv = Read_Int(xmlbuf, "<RefPosRainbowInv>", "</RefPosRainbowInv>", &refposrainbowInv);
	getrefposrainbowTime = Read_Int(xmlbuf, "<RefPosRainbowTime>", "</RefPosRainbowTime>", &refposrainbowTime);
	getrefposSolidDisp = Read_Int(xmlbuf, "<RefPosSolidDisp>", "</RefPosSolidDisp>", &refposSolidDisp);
	getrefposLineDisp = Read_Int(xmlbuf, "<RefPosLineDisp>", "</RefPosLineDisp>", &refposLineDisp);
	getrefposPointDisp = Read_Int(xmlbuf, "<RefPosPointDisp>", "</RefPosPointDisp>", &refposPointDisp);
	getmonoDisp = Read_Int(xmlbuf, "<MonoDisp>", "</MonoDisp>", &monoDisp);
	getparallaxeffect = Read_Int(xmlbuf, "<RefPosParallaxEffect>", "</RefPosParallaxEffect>", &parallaxeffect);
	getrefposPointSize = Read_Float(xmlbuf, "<RefPosPointSize>", "</RefPosPointSize>", &refposPointSize);
	getrefposPower = Read_Float(xmlbuf, "<RefPosPower>", "</RefPosPower>", &refposPower);
	getrefposDec = Read_Int(xmlbuf, "<RefPosDec>", "</RefPosDec>", &refposDec);
	getrefposSkip = Read_Int(xmlbuf, "<RefPosSkip>", "</RefPosSkip>", &refposSkip);
	getrefposKind = Read_Int(xmlbuf, "<RefPosKind>", "</RefPosKind>", &refposKind);


	getrefpostargetenable = Read_Int(xmlbuf, "<RefPosTargetEnable>", "</RefPosTargetEnable>", &refpostargetenable);
	getrefpostargetmodel = Read_Str(xmlbuf, "<RefPosTargetModel>", "</RefPosTargetModel>", refpostargetmodelname, MAX_PATH);
	getrefpostargetbone = Read_Str(xmlbuf, "<RefPosTargetBone>", "</RefPosTargetBone>", refpostargetbonename, MAX_PATH);



	int grassflag = 0;
	std::vector<ChaMatrix> grassmatvec;
	Read_Int(xmlbuf, "<GrassFlag>", "</GrassFlag>", &grassflag);
	if (grassflag == 1) {
		getgrassdiffuseR = Read_Float(xmlbuf, "<GrassDiffuseRateR>", "</GrassDiffuseRateR>", &grassdiffuseR);
		getgrassdiffuseG = Read_Float(xmlbuf, "<GrassDiffuseRateG>", "</GrassDiffuseRateG>", &grassdiffuseG);
		getgrassdiffuseB = Read_Float(xmlbuf, "<GrassDiffuseRateB>", "</GrassDiffuseRateB>", &grassdiffuseB);
		getgrassdiffuseA = Read_Float(xmlbuf, "<GrassDiffuseRateA>", "</GrassDiffuseRateA>", &grassdiffuseA);

		getgrassshapescaleX = Read_Float(xmlbuf, "<GrassShapeScaleX>", "</GrassShapeScaleX>", &grassshapescaleX);
		getgrassshapescaleY = Read_Float(xmlbuf, "<GrassShapeScaleY>", "</GrassShapeScaleY>", &grassshapescaleY);
		getgrassshapescaleZ = Read_Float(xmlbuf, "<GrassShapeScaleZ>", "</GrassShapeScaleZ>", &grassshapescaleZ);

		getgrassbendscale = Read_Float(xmlbuf, "<GrassBendScale>", "</GrassBendScale>", &grassbendscale);

		ChaMatrix grassmat;
		grassmat.SetIdentity();
		int result0 = 0;
		while (result0 == 0) {
			XMLIOBUF grassmatbuf;
			ZeroMemory(&grassmatbuf, sizeof(XMLIOBUF));
			int delpatflag = 0;
			int errorno = SetXmlIOBuf(xmlbuf, "<GrassMat>", "</GrassMat>", &grassmatbuf, delpatflag);
			
			if (errorno == 0) {
				result0 = Read_Matrix(xmlbuf, "<GrassMat>", "</GrassMat>", &grassmat);
				if (result0 == 0) {
					grassmatvec.push_back(grassmat);
				}
				else {
					break;
				}
			}
			else {
				break;
			}
		}
	}


	//modelposは必須ではない
	Read_Float(xmlbuf, "<ModelPositionX>", "</ModelPositionX>", &posx);
	Read_Float(xmlbuf, "<ModelPositionY>", "</ModelPositionY>", &posy);
	Read_Float(xmlbuf, "<ModelPositionZ>", "</ModelPositionZ>", &posz);

	//modelrotationは必須ではない
	Read_Float(xmlbuf, "<ModelRotationX>", "</ModelRotationX>", &rotx);
	Read_Float(xmlbuf, "<ModelRotationY>", "</ModelRotationY>", &roty);
	Read_Float(xmlbuf, "<ModelRotationZ>", "</ModelRotationZ>", &rotz);

	//DispRateは必須ではない
	ChaVector4 materialdisprate;
	materialdisprate.SetParams(1.0f, 1.0f, 1.0f, 1.0f);
	Read_Float(xmlbuf, "<DiffuseDispRate>", "</DiffuseDispRate>", &materialdisprate.x);
	Read_Float(xmlbuf, "<SpecularDispRate>", "</SpecularDispRate>", &materialdisprate.y);
	Read_Float(xmlbuf, "<EmissiveDispRate>", "</EmissiveDispRate>", &materialdisprate.z);
	Read_Float(xmlbuf, "<AmbientDispRate>", "</AmbientDispRate>", &materialdisprate.w);

	CallF( Read_Int( xmlbuf, "<CURRE>", "</CURRE>", &curre ), return 1 );
	CallF( Read_Int( xmlbuf, "<RGD>", "</RGD>", &rgd ), return 1 );

	CallF( Read_Int( xmlbuf, "<RefNum>", "</RefNum>", &refnum ), return 1 );
	int retimp;
	retimp = Read_Int( xmlbuf, "<ImpNum>", "</ImpNum>", &impnum );
	if( retimp ){
		//impnum = 1;
		impnum = 0;
	}

	Read_Int( xmlbuf, "<RGDMORPH>", "</RGDMORPH>", &morphindex );


	//2023/07/21
	std::vector<std::string> ikstopname;
	{
		XMLIOBUF custombuf;
		ZeroMemory(&custombuf, sizeof(XMLIOBUF));
		int errorno1 = SetXmlIOBuf(xmlbuf, "<CustomIKStopName>", "</CustomIKStopName>", &custombuf, 0);//このタグがある場合には　新しいファイルとみなす
		if (errorno1 == 0) {
			bool findikstopname = true;
			while (findikstopname) {
				XMLIOBUF stopikbuf;
				ZeroMemory(&stopikbuf, sizeof(XMLIOBUF));
				int delpatflag = 0;
				int errorno = SetXmlIOBuf(xmlbuf, "<IKStopName>", "</IKStopName>", &stopikbuf, delpatflag);
				if (errorno != 0) {
					findikstopname = false;
					break;
				}
				char stopname[256];
				ZeroMemory(stopname, sizeof(char) * 256);
				CallF(Read_Str(&stopikbuf, "<IKStopName>", "</IKStopName>", stopname, 256), return 1);
				//strncpy_s(stopname, 256, stopikbuf.buf + stopikbuf.pos, stopikbuf.bufleng - stopikbuf.pos);

				ikstopname.push_back(stopname);
			}
		}
		else {
			//古いファイルには　IKStopNameタグエントリーは無い　デフォルト設定する
			ikstopname.push_back("Shoulder");
			//ikstopname.push_back("UpperLeg");//2026/01/02 VRoidの名前と合わないのでコメントアウト
		}
	}


	//2023/09/25
	std::vector<std::string> latername;
	{
		bool findlater = true;
		while (findlater) {
			XMLIOBUF laterbuf;
			ZeroMemory(&laterbuf, sizeof(XMLIOBUF));
			int delpatflag = 0;
			int errorno = SetXmlIOBuf(xmlbuf, "<LaterTransparent>", "</LaterTransparent>", &laterbuf, delpatflag);
			if (errorno != 0) {
				findlater = false;
				break;
			}
			char strlatername[256];
			ZeroMemory(strlatername, sizeof(char) * 256);
			//strncpy_s(strlatername, 256, laterbuf.buf + laterbuf.pos, laterbuf.bufleng - laterbuf.pos);
			CallF(Read_Str(&laterbuf, "<LaterTransparent>", "</LaterTransparent>", strlatername, 256), return 1);

			latername.push_back(strlatername);
		}
	}



	char mmqopath[MAX_PATH] = {0};
	WCHAR wmodelfolder[MAX_PATH] = {0L};
	WCHAR wfilename[MAX_PATH] = {0L};

	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, modelfolder, MAX_PATH, wmodelfolder, MAX_PATH );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, filename, MAX_PATH, wfilename, MAX_PATH );
	swprintf_s( g_tmpmqopath, MULTIPATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, wfilename );
	g_tmpmqomult = modelmult;

	int inittimeline = 0;
	if (characnt == (charanum - 1)) {
		inittimeline = 1;
	}
	
	int setobjboundingblocknum = 40;
	if (getobjboundingblocknum == 0) {
		if ((objboundingblocknum >= 1) && (objboundingblocknum <= 2000)) {
			setobjboundingblocknum = objboundingblocknum;
		}
		else {
			_ASSERT(0);
			//out of range
			setobjboundingblocknum = 40;
		}
	}

	int setrefposmaxnum = 1;
	if (getrefposmaxnum == 0) {
		if ((refposmaxnum >= 1) && (refposmaxnum <= REFPOSMAXNUM)) {
			setrefposmaxnum = refposmaxnum;
		}
		else {
			_ASSERT(0);
			setrefposmaxnum = 1;
		}
	}
	int skipdefref = (int)(refnum != 0);//default_ref.refが無い場合にCModel::LoadFBXでdefault_ref.refを作るためのフラグ
	//int skipdefref = 0;//CModel::LoadFBXでCreateRigidElemReqを呼ぶ必要がある。FBXだけ読み込んでいる状態でdefault_refが必要。
	CModel* newmodel = 0;
	bool callfromcha = true;
	bool dorefreshtl = false;//2026/11/28 PostOpenChaFile()内からOnModelMenu(), OnAnimMenu()が呼ばれるのでここではfalse.
	newmodel = (this->m_FbxFunc)(callfromcha, 
		//(characnt == (charanum - 1)), 
		dorefreshtl,//2026/11/28
		skipdefref, inittimeline, ikstopname, (grassflag == 1), 
		setobjboundingblocknum, setrefposmaxnum);
	
	if (!newmodel) {
		_ASSERT(0);
		return 1;
	}

	ChaVector4 refposdiffuse = ChaVector4(1.0f, 1.0f, 1.0f, 1.0f);
	if ((getrefposdiffuseR == 0) && (refposdiffuseR >= 0.0f) && (refposdiffuseR <= 8.0f)) {
		refposdiffuse.x = refposdiffuseR;
	}
	if ((getrefposdiffuseG == 0) && (refposdiffuseG >= 0.0f) && (refposdiffuseG <= 8.0f)) {
		refposdiffuse.y = refposdiffuseG;
	}
	if ((getrefposdiffuseB == 0) && (refposdiffuseB >= 0.0f) && (refposdiffuseB <= 8.0f)) {
		refposdiffuse.z = refposdiffuseB;
	}
	if ((getrefposdiffuseA == 0) && (refposdiffuseA >= 0.0f) && (refposdiffuseA <= 1.0f)) {
		refposdiffuse.w = refposdiffuseA;
	}

	ChaVector4 refposCurrentDiffuse = ChaVector4(1.0f, 1.0f, 1.0f, 0.5f);
	if ((getrefposCurrentDiffuseR == 0) && (refposCurrentDiffuseR >= 0.0f) && (refposCurrentDiffuseR <= 8.0f)) {
		refposCurrentDiffuse.x = refposCurrentDiffuseR;
	}
	if ((getrefposCurrentDiffuseG == 0) && (refposCurrentDiffuseG >= 0.0f) && (refposCurrentDiffuseG <= 8.0f)) {
		refposCurrentDiffuse.y = refposCurrentDiffuseG;
	}
	if ((getrefposCurrentDiffuseB == 0) && (refposCurrentDiffuseB >= 0.0f) && (refposCurrentDiffuseB <= 8.0f)) {
		refposCurrentDiffuse.z = refposCurrentDiffuseB;
	}
	if ((getrefposCurrentDiffuseA == 0) && (refposCurrentDiffuseA >= 0.0f) && (refposCurrentDiffuseA <= 1.0f)) {
		refposCurrentDiffuse.w = refposCurrentDiffuseA;
	}

	bool refposrainbowmode = false;
	if (getrefposrainbow == 0) {
		refposrainbowmode = (refposrainbow == 1) ? true : false;
	}
	bool setrefposrainbowInv = false;
	if (getrefposrainbowInv == 0) {
		setrefposrainbowInv = (refposrainbowInv == 1) ? true : false;
	}
	bool setrefposrainbowTime = false;
	if (getrefposrainbowTime == 0) {
		setrefposrainbowTime = (refposrainbowTime == 1) ? true : false;
	}
	bool setrefposSolidDisp = true;//!!!!
	if (getrefposSolidDisp == 0) {
		setrefposSolidDisp = (refposSolidDisp == 1) ? true : false;
	}
	bool setrefposLineDisp = false;
	if (getrefposLineDisp == 0) {
		setrefposLineDisp = (refposLineDisp == 1) ? true : false;
	}
	bool setrefposPointDisp = false;
	if (getrefposPointDisp == 0) {
		setrefposPointDisp = (refposPointDisp == 1) ? true : false;
	}
	bool setmonoDisp = false;
	if (getmonoDisp == 0) {
		setmonoDisp = (monoDisp == 1) ? true : false;
	}
	bool setparallaxeffect = false;
	if (getparallaxeffect == 0) {
		setparallaxeffect = (parallaxeffect == 1) ? true : false;
	}
	else {
		//記述が無い古いバージョンの場合　trueに.
		setparallaxeffect = true;
	}
	float setrefposPointSize = 1.0f;
	if ((getrefposPointSize == 0) && (refposPointSize >= 0.1f) && (refposPointSize <= REFPOS_POINT_MAXTEXSIZE)) {
		setrefposPointSize = refposPointSize;
	}
	float setrefposPower = 0.5f;
	if ((getrefposPower == 0) && (refposPower >= REFPOS_POINT_MINPOW) && (refposPower <= REFPOS_POINT_MAXPOW)) {
		setrefposPower = refposPower;
	}
	int setrefposDec = 25;
	if ((getrefposDec == 0) && (refposDec >= 1) && (refposDec <= REFPOS_POINT_MAXDEC)) {
		setrefposDec = refposDec;
	}
	bool setrefposSkip = false;
	if (getrefposSkip == 0) {
		setrefposSkip = (refposSkip == 1) ? true : false;
	}
	else {
		//記述が無い古いバージョンの場合　trueに.
		setrefposSkip = true;
	}
	int setrefposKind = POINTSPRITE_1234;
	if ((getrefposKind == 0) && (refposKind >= 0) && (refposKind < POINTSPRITE_MAX)) {
		setrefposKind = refposKind;
	}

	newmodel->SetRefPosDiffuseRate(refposdiffuse);
	newmodel->SetRefPosCurrentDiffuseRate(refposCurrentDiffuse);
	newmodel->SetRefPosRainbowMode(refposrainbowmode);
	newmodel->SetRefPosRainbowInv(setrefposrainbowInv);
	newmodel->SetRefPosRainbowTime(setrefposrainbowTime);
	newmodel->SetRefPosSolidDisp(setrefposSolidDisp);
	newmodel->SetRefPosLineDisp(setrefposLineDisp);
	newmodel->SetRefPosPointDisp(setrefposPointDisp);
	newmodel->SetMonoFlag(setmonoDisp);
	newmodel->SetRefPosParallaxEffect(setparallaxeffect);
	newmodel->SetRefPosPointSize(setrefposPointSize);
	newmodel->SetRefPosPow(setrefposPower);
	newmodel->SetRefPosDec(setrefposDec);
	newmodel->SetRefPosSkip(setrefposSkip);
	newmodel->SetRefPosTexKind(setrefposKind);
	if (setrefposKind != POINTSPRITE_1234) {
		newmodel->RemakeConstantBuffers();//必要
	}
	
	bool brefpostargetenable = (refpostargetenable == 1) ? true : false;
	newmodel->SetRefPosTargetEnable(brefpostargetenable);
	

	REFPOSTARGETELEM refpostargetelem;
	refpostargetelem.Init();
	refpostargetelem.getwmodelname = getrefpostargetmodel;
	refpostargetelem.getbonename = getrefpostargetbone;
	if (getrefpostargetmodel == 0) {
		WCHAR wfilename1[MAX_PATH] = { 0L };
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED,
			refpostargetmodelname, -1, wfilename1, MAX_PATH);
		wcscpy_s(refpostargetelem.wmodelname, MAX_PATH, wfilename1);
	}
	if (getrefpostargetbone == 0) {
		strcpy_s(refpostargetelem.bonename, MAX_PATH, refpostargetbonename);
	}
	m_refpostargetmap[newmodel] = refpostargetelem;


	//newmodel->m_tmpmotspeed = m_motspeed;
	if (grassflag == 1) {

		ChaVector4 grassdiffuse = ChaVector4(1.0f, 1.0f, 1.0f, 1.0f);
		if ((getgrassdiffuseR == 0) && (grassdiffuseR >= 0.0f) && (grassdiffuseR <= 20.0f)) {
			grassdiffuse.x = grassdiffuseR;
		}
		if ((getgrassdiffuseG == 0) && (grassdiffuseG >= 0.0f) && (grassdiffuseG <= 20.0f)) {
			grassdiffuse.y = grassdiffuseG;
		}
		if ((getgrassdiffuseB == 0) && (grassdiffuseB >= 0.0f) && (grassdiffuseB <= 20.0f)) {
			grassdiffuse.z = grassdiffuseB;
		}
		if ((getgrassdiffuseA == 0) && (grassdiffuseA >= 0.0f) && (grassdiffuseA <= 1.0f)) {
			grassdiffuse.w = grassdiffuseA;
		}

		ChaVector3 grassshapescale = ChaVector3(1.0f, 1.0f, 1.0f);
		if ((getgrassshapescaleX == 0) && (grassshapescaleX >= 0.0f) && (grassshapescaleX <= 20.0f)) {
			grassshapescale.x = grassshapescaleX;
		}
		if ((getgrassshapescaleY == 0) && (grassshapescaleY >= 0.0f) && (grassshapescaleY <= 20.0f)) {
			grassshapescale.y = grassshapescaleY;
		}
		if ((getgrassshapescaleZ == 0) && (grassshapescaleZ >= 0.0f) && (grassshapescaleZ <= 20.0f)) {
			grassshapescale.z = grassshapescaleZ;
		}

		float setgrassbendscale = 1.0f;
		if ((getgrassbendscale == 0) && (grassbendscale >= 0.0f) && (grassbendscale <= 20.0f)) {
			setgrassbendscale = grassbendscale;
		}

		newmodel->SetGrassDiffuseRate(grassdiffuse);
		newmodel->SetGrassShapeScale(grassshapescale);
		newmodel->SetGrassBendScale(setgrassbendscale);


		CGrassElem* newgrasselem = new CGrassElem(newmodel);
		if (!newgrasselem) {
			_ASSERT(0);
			abort();
			return 1;
		}
		
		int grassnum = (int)grassmatvec.size();
		int grassindex;
		for (grassindex = 0; grassindex < grassnum; grassindex++) {
			newgrasselem->AddGrassMat(grassmatvec[grassindex]);
		}

		dstgrasselemvec.push_back(newgrasselem);
	}
	else {
		newmodel->SetGrassFlag(false);
	}

	newmodel->SetModelPosition(ChaVector3(posx, posy, posz));
	newmodel->SetModelRotation(ChaVector3(rotx, roty, rotz));
	newmodel->CalcModelWorldMatOnLoad(m_footrigdlg);

	newmodel->SetMaterialDispRate(materialdisprate);
	if (getmodeldisp == 0) {
		newmodel->SetModelDisp((modeldisp == 1) ? true : false);
	}
	else {
		newmodel->SetModelDisp(true);
	}


	int laternamenum = (int)latername.size();
	int laterno;
	for (laterno = 0; laterno < laternamenum; laterno++) {
		newmodel->AddLaterTransparent(latername[laterno]);
	}
	newmodel->MakeLaterMaterial();

	{
		WCHAR stfilename[MAX_PATH] = { 0L };
		ZeroMemory(stfilename, sizeof(WCHAR) * MAX_PATH);
		swprintf_s(stfilename, 256, L"%s.stf", newmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, stfilename);

		CShaderTypeFile stfile;
		stfile.LoadShaderTypeFile(pathname, newmodel);
		newmodel->RemakeHSVToonTexture(nullptr);//2024/02/13
	}


	{
		WCHAR digfilename[MAX_PATH] = { 0L };
		ZeroMemory(digfilename, sizeof(WCHAR) * MAX_PATH);
		swprintf_s(digfilename, 256, L"%s.dig", newmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, digfilename);

		CDispGroupFile digfile;
		digfile.LoadDispGroupFile(pathname, newmodel);
	}

	{
		WCHAR moafilename[MAX_PATH] = { 0L };
		ZeroMemory(moafilename, sizeof(WCHAR) * MAX_PATH);
		swprintf_s(moafilename, 256, L"%s.moa", newmodel->GetFileName());

		WCHAR pathname[MAX_PATH] = { 0L };
		swprintf_s(pathname, MAX_PATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, moafilename);

		CMAFile moafile;
		moafile.LoadMAFile(pathname, newmodel);
	}


	if( refnum > 0 ){
		int refcnt;

		for( refcnt = 0; refcnt < refnum; refcnt++ ){
			XMLIOBUF refbuf;
			ZeroMemory( &refbuf, sizeof( XMLIOBUF ) );
			CallF( SetXmlIOBuf( xmlbuf, "<RefFile>", "</RefFile>", &refbuf, 0 ), return 1 );
			
			char reffile[MAX_PATH] = {0};
			CallF( Read_Str( &refbuf, "<RefFile>", "</RefFile>", reffile, MAX_PATH ), return 1 );
			WCHAR wreffile[MAX_PATH] = {0L};
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, reffile, MAX_PATH, wreffile, MAX_PATH );
			swprintf_s( g_tmpmqopath, MULTIPATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, wreffile );

			if (refcnt >= 1) {//refcnt == 0 の１つのめのrefファイルdefault_ref.refはm_FBXFuncで読み込む
				int chkret;
				chkret = (this->m_RefFunc)();
				if ((chkret != 0) && (chkret != 2)) {
					_ASSERT(0);
					return 1;
				}
			}
		}
	}

	if( impnum > 0 ){
		int impcnt;

		for( impcnt = 0; impcnt < impnum; impcnt++ ){
			XMLIOBUF refbuf;
			ZeroMemory( &refbuf, sizeof( XMLIOBUF ) );
			CallF( SetXmlIOBuf( xmlbuf, "<ImpFile>", "</ImpFile>", &refbuf, 0 ), return 1 );
			
			char impfile[MAX_PATH] = {0};
			CallF( Read_Str( &refbuf, "<ImpFile>", "</ImpFile>", impfile, MAX_PATH ), return 1 );
			WCHAR wimpfile[MAX_PATH] = {0L};
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, impfile, MAX_PATH, wimpfile, MAX_PATH );
			swprintf_s( g_tmpmqopath, MULTIPATH, L"%s\\%s\\%s", m_wloaddir, wmodelfolder, wimpfile );

			int chkret2;
			chkret2 = (this->m_ImpFunc)();
			if ((chkret2 != 0) && (chkret2 != 2)) {
				_ASSERT(0);
				return 1;
			}
		}
	}

	CallF( (this->m_ReMenu)( curre, 0 ), return 1 );
	CallF( (this->m_RgdMenu)( rgd, 0 ), return 1 );
	CallF( (this->m_MorphMenu)( morphindex ), return 1 );
	CallF( (this->m_ImpMenu)( 0 ), return 1 );

	newmodel->CreateBtObject(limitdegflag, 1);//初回
	//newmodel->CalcBoneEul(-1);//


	return 0;
}


int CChaFile::ReadWall(XMLIOBUF* xmlbuf)
{
	float boxsize = 1.0f;
	int wallw = 1;
	int wallh = 1;
	float wallx = 0.0f;
	float wally = 0.0f;
	float wallz = 0.0f;
	float wallrot = 0.0f;

	CallF(Read_Float(xmlbuf, "<BOXSIZE>", "</BOXSIZE>", &boxsize), return 1);
	CallF(Read_Int(xmlbuf, "<WALLW>", "</WALLW>", &wallw), return 1);
	CallF(Read_Int(xmlbuf, "<WALLH>", "</WALLH>", &wallh), return 1);
	CallF(Read_Float(xmlbuf, "<WALLPOSX>", "</WALLPOSX>", &wallx), return 1);
	CallF(Read_Float(xmlbuf, "<WALLPOSY>", "</WALLPOSY>", &wally), return 1);
	CallF(Read_Float(xmlbuf, "<WALLPOSZ>", "</WALLPOSZ>", &wallz), return 1);
	CallF(Read_Float(xmlbuf, "<WALLROT>", "</WALLROT>", &wallrot), return 1);


	return 0;

}