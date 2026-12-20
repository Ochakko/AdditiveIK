#ifndef CHAFILEH
#define CHAFILEH

//#include <d3dx9.h>
#include <ChaVecCalc.h>
#include <coef.h>
#include <XMLIO.h>

#include <vector>
#include <string>
#include <unordered_map>

class CModel;
class BPWorld;
class CFrameCopyDlg;
class CGrassElem;
class CFootRigDlg;

#include "../AdditiveIK/StructHistory.h"

typedef struct tag_refpostargetelem
{
	tag_refpostargetelem() {
		Init();
	};
	void Init() {
		getwmodelname = 0;
		ZeroMemory(wmodelname, sizeof(WCHAR) * MAX_PATH);
		getbonename = 0;
		ZeroMemory(bonename, sizeof(char) * MAX_PATH);
	};

	int getwmodelname;
	WCHAR wmodelname[MAX_PATH];
	int getbonename;
	char bonename[MAX_PATH];
}REFPOSTARGETELEM;


class CChaFile : public CXMLIO
{
public:
	CChaFile();
	virtual ~CChaFile();

	int WriteChaFile(bool limitdegflag, BPWorld* srcbpw, WCHAR* projdir, WCHAR* projname, 
		std::vector<MODELELEM>& srcmodelindex, float srcmotspeed, 
		std::unordered_map<CModel*, CFrameCopyDlg*> srcselbonedlgmap,
		std::vector<CGrassElem*> srcgrasselemvec,
		DOLLYELEM2* srccameraonload);
	int LoadChaFile(bool limitdegflag, WCHAR* strpath,
		CFootRigDlg* srcfootrigdlg,
		CModel* (*srcfbxfunc)( bool callfromcha, bool dorefreshtl, int skipdefref, int inittimelineflag, 
			std::vector<std::string> ikstopname, bool srcgrassflag, int setobjboundingblocknum, int srcrefposmaxnum),
		int (*srcReffunc)(), int (*srcImpFunc)(), int (*srcGcoFunc)(), int (*srcGrassFunc)(WCHAR* srcpath),
		int (*srcReMenu)( int selindex1, int callbymenu1 ), 
		int (*srcRgdMenu)( int selindex2, int callbymenu2 ), 
		int (*srcMorphMenu)( int selindex3 ), int (*srcImpMenu)( int selindex4 ),
		std::vector<CGrassElem*>& dstgrasselemvec,
		DOLLYELEM2* dstcameraonload, CAMERADISTPARAMS* dstdistparams);

private:
	virtual int InitParams();
	virtual int DestroyObjs();

	int WriteFileInfo();
	int WriteChara(bool limitdegflag, MODELELEM* srcme, WCHAR* projname, 
		std::unordered_map<CModel*, CFrameCopyDlg*> srcselbonedlgmap,
		CGrassElem* srcgrasselem);

	//int CheckFileVersion( XMLIOBUF* xmliobuf );
	int ReadProjectInfo( XMLIOBUF* xmliobuf, int* charanumptr );
	int ReadChara(bool limitdegflag, int charanum, int characnt, std::vector<CGrassElem*>& dstgrasselemvec, XMLIOBUF* xmliobuf);
	//int ReadMotion( XMLIOBUF* xmliobuf, WCHAR* modelfolder, CModel* modelptr );
	int ReadWall(XMLIOBUF* xmliobuf);


private:
	std::vector<MODELELEM> m_modelindex;
	WCHAR m_newdirname[MAX_PATH];

	WCHAR m_wloaddir[MAX_PATH];
	char m_mloaddir[MAX_PATH];

	CFootRigDlg* m_footrigdlg;//外部データ

	CModel* (*m_FbxFunc)(bool callfromcha, bool dorefreshtl, int skipdefref, int inittimelineflag, 
		std::vector<std::string> ikstopname, bool srcgrassflag, int setobjboundingblocknum, int srcrefposmaxnum);
	int (*m_RefFunc)();
	int (*m_ImpFunc)();
	int (*m_GcoFunc)();
	int (*m_GrassFunc)(WCHAR* srcpath);
	int (*m_ReMenu)( int selindex, int callbymenu );
	int (*m_RgdMenu)( int selindex, int callbymenu );
	int (*m_MorphMenu)( int selindex );
	int (*m_ImpMenu)( int selindex );

	float m_motspeed;

	std::map<CModel*, REFPOSTARGETELEM> m_refpostargetmap;
};

#endif