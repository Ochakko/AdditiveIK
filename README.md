# AdditiveIK
Software to IK motion capture as if it were brushed.  DirectX 12. FBX Input/Output. Bullet physics compatible.<br>
<br>
モーションキャプチャをブラシで盛るようにIK編集するソフト.<br>
DirectX12対応. fbx入出力. BulletPhysics対応.<br>
前作EditMot+HLSL魔導書+DirectX12魔導書というところからのリスタート.<br>
MITランセンス.<br>
<br>
# ScreenShot
![TopFig20261206](ScreenShots/SS_For10085/SS_To10085_5_0.png "トップ絵20261205")<br>
Fig. ver 1.0.0.85 残像Num散スプライトあぷで(えすあーるしーさいずx).<br>
<br>
![TopFig20260816](ScreenShots/SS_For10078/SS_MoaTest_01_01.png "トップ絵20260817")<br>
Fig. ver 1.0.0.78 草ムーバー.<br>
<br>
![TopFig20260704](ScreenShots/SS_For10075/SS_NumSanSprite_Adjusting_4_01_01.png "絵20260704")<br>
Fig. ver 1.0.0.75 残像Num散スプライト.<br>
<br>
![TopFig20260505](ScreenShots/SS_For10067/SS_RefPos4D_01_01_50per.png "絵20260505")<br>
Fig. ver 1.0.0.67開発中 RefPos4D ４次元スイッチが入った時【UnityAsset】ithapyFantasy, CosmoDragonGirl, FantasyAnimal読込.<br>
<br>
![TopFig20260101](ScreenShots/SS_202601/AdditiveIK_10057_BlendShape_1_Trim1.png "絵20260101")<br>
Fig. ver 1.0.0.57 BlendShape機能修正【UnityAsset】Humanoid 3D character_smP02_REN. Japan Countryside (Anime Environment)..<br>
<br>
![TopFig0](ScreenShots/0_AdditiveIK_1003_IndexOfMovie_0_W800.png "トップ絵0")<br>
Fig.0 New Feature of AdditiveIK.<br>
<br>
![TopFigA](ScreenShots/SS_For10035/AdditiveIK_10035_W860.png "トップ絵A")<br>
Fig.A モーションキャプチャ＋物理シミュをベイク (model:VRoid).<br>
<br>
![TopFig1](ScreenShots/1009_Shaders_Annotation.png "トップ絵1")<br>
Fig.1 ver1.0.0.9以降のシェーダまとめの図 (model:VRoid).<br>
<br>
![TopFig2](ScreenShots/AdditiveIK_To1001_SS1_800.png "トップ絵2")<br>
Fig.2 ScreenShot of this Application(OnLargeWindowMode).<br>
<br>
![TopFig3](ScreenShots/AdditiveIK_To10013_ShadingAlphaAlphaTest_Annotaion.png "トップ絵3")<br>
Fig.3 ShadingAlpha with AlphaTest　(UnityAsset TheHuntを読込. model:VRoid<br>
　　　ShadingAlpha:ライトの当たり方に応じてリアルタイム透明度変化<br>
　　　AlphaTest:指定透明度よりも小さい透明度の描画をスキップ).<br>
<br>
![TopFig4](ScreenShots/AdditiveIK_1003_PracKick_2_W800.png "トップ絵4")<br>
Fig.4 Multiple Model (UnityAsset HQ Retro Farmhouseを読込. model:VRoid).<br>
<br>
![TopFig5](ScreenShots/SS_FlyingCity_4_2_W800.png "トップ絵5")<br>
Fig.5 PlayFbxCameraAnim (UnityAsset TheHuntを読込. model:VRoid).<br>
<br>
![TopFig6](ScreenShots/SS_For10031/AdditiveIK_10031_OX_1_900.png "トップ絵6")<br>
Fig.6 (UnityAsset FantasyTownを読込  model:VRoid).<br>
<br>
![TopFig7](ScreenShots/SS_For10052/SS_AdditiveIK_10052_FootRig_2_0-3.png "トップ絵7")<br>
Fig.7 (ただの走るモーション＋FootRig足曲げ接地  model:UnityAsset CosmoDragonGirl).<br>
https://youtu.be/tSSufCXFsdk<br>
<br>
![TopFig8](ScreenShots/SS_For10033/FootRig_HDiffMax_Cmp3_1_Annotation.png "トップ絵8")<br>
Fig.8 (足曲げを調整可能なFootRig model:VRoid).<br>
<br>
![TopFig9](ScreenShots/SS_For10036/SS_AdditiveIK_10036_MOA2_1_Trim.png "トップ絵9")<br>
Fig.9 (モーションアクセラレータMOA2.0 model作成:ぼおんさん).<br>
MOA2.0 https://youtu.be/GFEmF8dnV_M<br>
<br>
![TopFig10](ScreenShots/SS_For10052/SS_AdditiveIK_Water.png "トップ絵10")<br>
Fig.10 (シーンの中でモーション編集 model:UnityAsset CosmoDragonGirl FantasyAnimal ithappyFantasy).<br>
<br>
<br>
<br>
# 免責<br>
このソフトにより問題が起きたとしてもその責任は持ちません。<br>
自己責任でお願いします。<br>
<br>
<br>
# Concept<br>
モーションキャプチャを編集してゲーム用モーションに.<br>
モーションを何も無いところから作るのは難しい.<br>
それでも自分のゲームのモーションは自分で作りたい.<br>
モーキャプの動きを活かしつつ　ゲーム性をブラシで盛る.<br>
元のモーションを潰さずに盛るように編集する方法で  モーションキャプチャがゲーム用モーションになる.<br>
FBXファイルにしてUnityへ.<br>
全てのフレームにキーがあるモーションキャプチャの編集には専用ソフトが必要.<br>
AdditiveIKはそのためのソフトです.<br><br>
<br>
<br>
# Usage (使い方)<br>
入力用のfbxの準備の仕方<br>
　UnityAssetをUnityでfbxエクスポートする場合<br>
　全てのマテリアルのシェーダーをStandardにするとfbxにテクスチャ名が出力される<br>
　それ用のEditorスクリプトをみつけてきて使っています<br>
メニュー<br>
　２段構成プレートメニュー<br>
　１段目は常時固定メニュー. ２段目はカエルボタンクリックで変化.<br>
　メニューに対するGUIは右ペインウインドウに表示.<br>
IK編集<br>
　編集したいフレーム(時間横軸)範囲をロングタイムラインの四角マークをマウスで囲むようにドラッグして選択<br>
　Brushプレートメニューで編集ウェイト曲線のパラメータを設定<br>
　Brush設定によるウェイトカーブはタイムライン上に白い線で表示<br>
　ジョイントマークをマウスドラッグしてIK<br>
　元の動きを潰さずにドラッグした分だけの姿勢をウェイトを掛けて足す.<br>
　IK階層数を大きくしてもIKStop設定ジョイントでドラッグ効果は止まる.<br>
　IKStopはジョイント右クリックでオンオフ.<br>
アンドゥリドゥ<br>
　モーション編集とブラシ設定とフレーム選択に関して処理の巻き戻しと再実行が可能<br>
　アンドゥ及びリドゥボタンはCameraAndIKプレートメニューで表示<br>
　画面左上にR(数字)、W(数字)の表示がある　読込バッファ番号と書き込みバッファ番号を示す<br>
　R位置番号はアンドゥするたびに１つ減る<br>
　W位置番号は常にバッファの最後の番号<br>
　R番号W番号は　アンドゥリドゥによって　どの状態に戻ったのかを確認するためのもの<br>
高回転モードと計算スレッド数<br>
　姿勢計算はマルチスレッド化されていて描画と同時進行で計算<br>
　DispAndLimitsプレートメニューのHighRpmチェックは姿勢計算のスレッド回転を速くする<br>
　HighRpmはプレビュー時(プレイヤーボタンのプレイを押したとき)に機能する<br>
　HighRpmオン時にはプレビュー時にCPU稼働率が高くなり描画が速くなる<br>
　DispAndLimitsプレートメニューのUpdateThreadsスライダーで計算スレッド数を設定<br>
　UpdateThreadsは１モデルに対してのスレッド数<br>
　読み込みモデル数とコンピュータのCPUコア数によって速く描画できるスレッド数は異なる<br>
角度制限<br>
　読み込み済のモーションの動く範囲を可動範囲としてワンボタン設定可能<br>
　LimitEulerプレートメニューの<br>
　FromCurrentMotionボタンとFromAllRetargetedMotionでワンボタン設定<br>
　角度制限はCameraAndIKプレートメニューのLimitEulボタンでオンオフする<br>
　IK時に設定した制限角度で止まる<br>
　CameraAndIKプレートメニューのScrapingボタンオンの時には<br>
　１つでも可動軸があるとその軸に関して動く<br>
　指などの制限が厳しい設定下で動かしたい場合にScrapingを使用<br>
位置コンストレイント<br>
　ジョイント右クリックでコンストレイントジョインを指定<br>
　位置コンストレイントはIK時またはConstExecuteボタン押下時に働く<br>
　CameraAndIKプレートメニューのConstRefreshを押したときの位置にジョイントをコンスト<br>
　LimitEulをオンにして使うことを想定(無理な方向へ曲がらないように)<br>
カスタムRig<br>
　操作用メッシュを表示したいジョイントを右クリックしてCreateNewRigで作成設定<br>
　マウスのX方向Y方向それぞれのドラッグに対してXYZの度の軸を回転するかを指定<br>
　回転には符号付きの倍率を設定<br>
　RigによるIKは5階層まで伝達可能だがRigからRigも呼ぶことが出来るので５階層以上も可能<br>
　Rig操作のオンオフはCameraAndIKプレートメニューのRigボタンで行う<br>
コピーペースト<br>
　ソフトを終了しても残るコピー履歴機能により手間を削減<br>
　コピーの際にメモを記述可能で履歴画面に表示される<br>
　コピー履歴表示のソートカットボタンは上段カエルボタンを押して表示<br>
　最新を選択のチェックを外すと過去の履歴を選ぶことが出来るようになる<br>
SymCopy<br>
　対称コピー<br>
　選択フレーム範囲のモーションに対して対称コピーを行う　ペーストボタンで貼り付け<br>
　ショートカットボタンは上段カエルボタンで表示<br>
　ボタンを押して出てくるメニューでSymDirAndSymPosAndSymScale選択推奨<br>
補間<br>
　補間(Interpolation)ショートカットボタンは上段カエルボタンで表示<br>
　補間計算は選択フレーム範囲の最初と最後のフレームに対して行う<br>
　補間計算時にはBrushプレートメニューで選択したウェイト曲線を使用<br>
　通常の補間をしたい場合にはZBrushにUpCos選択 TopPosを100にして補間ボタン押下<br>
Smooth平滑化<br>
　平滑化ボタンはCameraAndIKプレートメニューにある<br>
　ボタンを右クリックで設定してから実行、左クリックは前回の設定で実行<br>
　ノイズの除去に効果がある<br>
　補間とは違って姿勢を考慮せずにオイラー角を直接計算するのでHipsに使うと体が傾くことがある<br>
物理シミュレーション<br>
　bulletPhysicsによる物理シミュレーション<br>
　RigidParamsプレートメニューで設定<br>
　Validにチェックを入れてToAllボタンで全身に剛体が入る<br>
　髪の毛ジョイントはneckジョイント選択後ToolWindowのjointマークスキップresetを押すと表示<br>
　シミュレーションしたいボーン(剛体)に対してRigidBodySimulationチェックボックスにチェック<br>
　プレイヤーボタンのグレーの再生ボタンで物理シミュ開始<br>
　BulletPhysicsプレートメニューのCalcCountスライダーで１フレーム当たりの物理計算回数を設定<br>
　CalcCountは通常１.
　大きいCalcCount値で安定することもあるが環境依存で大きくすることにより暴れることもある<br>
カメラ履歴<br>
　アセットの編集場所へすばやくカメラを移動可能<br>
　上段カエルボタンでカメラ履歴ボタンを表示<br>
　CameraAndIKプレートメニューのカメラボタンドラッグでカメラ設定後<br>
　履歴ウインドウのGetボタンで値として取得　Saveでメモ付き保存<br>
　ラジオボタン選択で履歴の場所にカメラ移動<br>
表示<br>
　DispAndLimitプレートメニューのShaderTypeでAuto, PBR, STD, NOLIGHTを切り替え可能に.<br>
　法線マップを設定していないモデルに対してPBRを選択すると　法線が０となり黒い表示になることに注意<br>
　ShaderTypeでAUTOを選んだ場合のシェーダー設定は以下<br>
　　スキンメッシュについては　[Albedo無しまたはNormal有またはMetal有]->PBR,　[Albedoだけ有またはテクスチャ１つも無し]->NOLIGHT<br>
　　非スキンメッシュについては　[Albedo無しまたはNormal有またはMetal有]->PBR,　[Albedoだけ有またはテクスチャ１つも無し]->STD<br>
　スキンメッシュと非スキンメッシュそれぞれのShaderTypeに対して　不透明、半透明、半透明常時上書きの設定があり自動設定<br>
　DispGroupプレートメニューでメッシュごとにグループ指定<br>
　　設定画面としてはモデルパネルで選択したモデル単位<br>
　　複数モデルを横断してグループ番号の小さい順に描画<br>
　　グループ番号１以外は強制的に半透明として描画<br>
　　メッシュ右クリックから類似する名前のメッシュの一括処理が可能<br>
　LaterTransparentプレートメニューでメッシュ内の透過テクスチャ描画順を指定<br>
　Shaderプレートメニュー<br>
　　マテリアル名ボタン押下で設定、見出しボタン押下で選択モデルの全マテリアルに対して設定<br>
　　シェーダータイプとしてAuto, PBR, Std., NoLightの４種類から選択<br>
　　PBRは法線テクスチャまたはメタルスムーステクスチャのどちらかが設定されている場合を想定<br>
　　Autoを選ぶと設定具合をみて自動的にマテリアルごとにPBR, Std.,NoLightを振り分け<br>
　Shadowプレートメニュー<br>
　　デプスシャドウです　セルフシャドウも表示されます<br>
　　影の向きはLightプレートメニューで設定したライトの番号で指定(1から8までのボタン)<br>
　　シャドウ用のカメラの位置から上記ライトの向きに影は落ちます<br>
　　シャドウライト位置と対象物間に遮るオブジェクトがある場合plus up設定でライトを持ち上げる<br>
　　影の明るさは0.0で真っ黒、1.0でdiffuse色<br>
　　シャドウカメラの位置設定にはカメラのターゲット位置が関係する<br>
　　ジョイントを選択後にDispAndLimitsメニューのLockCameraToSelectedJointチェックで
　　選択したジョイントの位置をカメラターゲット位置にすることが可能<br>
　　カメラのターゲット位置によっても影の落ち方は変わる<br>
　HDRP<br>
　　Lightプレートメニューで設定可能なライトの強さは1.0よりも大きい3.0.<br>
　　Shaderプレートメニューで設定可能なマテリアルごとのライト倍率最大値は5.0.<br>
　　SahderでStd.を選んで　ライトを1.0より大きくすると　自動的にBloomが掛かる.<br>
　bvh2Fbxバッチ<br>
　　bvhファイルをfbxファイルに変換.<br>
　　扱うことが出来るbvhのタイプは限定的(回転順序には対応.軸の違いには未対応).<br>
　　CMU(カーネギーメロン大学)のMotionBruilderFriendlyタイプのサンプルでテスト.<br>
　retargetバッチ<br>
　　指定フォルダ内のfbxを選択中のモデルにリターゲット<br>
　　モーションのボーン名とモデルのボーン名の対応表*.rtg(テキストファイル)が必要<br>
　　Test/RetargetSettingFileExampleフォルダに*.rtgの例を同梱<br>
　　Testフォルダの*.rtgのファイル名は Model名_モーション種類.rtg<br>
　　指定フォルダにretarget.rtgという名前で*.rtgファイルを置く必要有<br>
<br>
<br>
<br>
# UpdateLog<br>
[UpdateLog.txt](UpdateLog.txt)<br>
<br>
<br>
<br>
# 開発環境(ソフトウェア SW)<br>
　fbxを扱うにはMayaが必須と言えます<br>
　Mayaは趣味の人？に対しては安価で？提供されている<br>
　（インディー契約の条件については以下のページ）<br>
　https://area.autodesk.jp/product/maya-3ds-max-indie/<br>
<br>
　開発環境(2026/12/13時点)の変更点。<br>
　FBXSDKを2020.3.12(VC2022)にバージョンアップ<br>
　https://www.autodesk.com/products/fbx/ <br>
<br>
<br>
　開発環境(2026/10/10時点)の変更点。<br>
　FBXSDKを2020.3.11(VC2022)にバージョンアップ<br>
　https://www.autodesk.com/products/fbx/ <br>
<br>
<br>
　開発環境(2026/05/02時点)の変更点。<br>
　FBXSDKは2020.3.9(VC2022)<br>
　Unity3D 6000系の最新<br>
　プロが作ったアセットをUnityAssetStoreでゲットしてUnity3Dでfbx出力<br>
　https://assetstore.unity.com/?locale=ja-JP <br>
　AdditiveIKでfbxを読み込んでモーション編集<br>
　その際にfbxに変換するよりも、もともとfbxで入っているものをMayaで調整する方が状態が良い<br>
<br>
<br>
　開発環境(2024/06/26時点)を書きます。<br>
　OS Windows11 Pro<br>
　VisualStudio2022Pro(VisualStudioSubscription)<br>
　MayaIndie(Subscription FBXの確認はMayaでする)<br>
　Unity3D 2022LTS(2022.3.30)<br>
　プロが作ったアセットをUnityAssetStoreでゲットしてUnity3Dでfbx出力<br>
　AdditiveIKでfbxを読み込んでモーション編集<br>
　https://assetstore.unity.com/?locale=ja-JP <br>
　FBXSDKは2020.3.4(VC2022)<br>
　https://www.autodesk.com/products/fbx/ <br>
　Microsoft MultiThreadLibrary PPL.<br>
<br>
　DirectX12 (githubのMicrosoftのDirectXTK12)<br>
　DirectXTK12のライセンスは3rd_LICENSE/DirectXTK12_LICENSE<br>
<br>
　DirectXTex (githubのMicrosoftのDirectXTex)<br>
　DirectXTexのライセンスは3rd_LICENSE/DirectXTex_LICENSE<br>
<br>
　githubのbullet physics ver2.89<br>
　https://pybullet.org/wordpress/ <br>
　bullet physicsのライセンスは3rd_LICENSE/bulletPhysics_license.txt<br>
<br>
　HLSLシェーダーの魔導書のMiniEngine<br>
　https://github.com/shoeisha-books/hlsl-grimoire-sample <br>
　魔導書コードのライセンスは3rd_LICENSE/hlsl-grimoire_LICENSE<br>
<br>
　DirectX12の魔導書のサンプルを使用<br>
　ライセンスは3rd_LICENSE/dx12-grimoire_LICENSE<br>
<br>
　MicrosoftのDXUT11のDXUTTimerを使っています.<br>
<br>
　gltf(vrm)の読み込みにtinygltfを使用<br>
　https://github.com/syoyo/tinygltf<br>
　ライセンスは3rd_LICENSE/tinygltf_LICENSE<br>
<br>
　SonyPlayStation用のゲームパッドDualSenseを使用するために
　sonichopeさんのDS4HidInputを使用<br>
　https://github.com/sonichope/DS4HidInput<br>
　ライセンスは3rd_LICENSE/DS4HidInput_LICENSE<br>
<br>
　Testディレクトリのモデル作成にVRoidStudioを使用します<br>
　https://vroid.com/studio<br>
<br>
<br>
# 開発環境(ハードウェア HW)
【購入したUnityAssetを60fps以上の描画速度で動かしながらモーション編集 シーン編集したい】<br>
<br>
2026/5/12<br>
　　【Amazon.co.jp限定】Elgato Stream Deck XL エルガトストリームデックXL【32キー配列】を注文<br>
　　https://www.elgato.com/jp/ja<br>
 　　上記の３２個のカスタムボタンで <br>
　　モード切替 モード選択 設定数値アップダウン などをワンタッチ化する予定<br>
2026/1/31からの環境<br>
　　120Hz,55型の4KTV(3840x2160)導入<br>
　　nVidiaControlでTVのリフレッシュレート設定<br>
　　最近はTVのリフレッシュレート以上の頻度では描画はしないらしいのでそのように設定<br>
　　文字も絵も見易くなりました(以前と全然違う位に)<br>
2026/1からの環境<br>
　　ビデオカードと電源をGeForce RTX5070Ti 16GBとPCIE5.1対応850W電源に換装.<br>
　　(30fpsの4KTVが60fps表示になりました. <br>
　　AdditiveIK自体の描画速度はあまり変わりませんでした.
　　ですがTVが2倍速, ビデオメモリが30%増, DLSS4対応？になりました.
　　新機能を調べたりしようと思います.)<br>
2025/5からの環境<br>
　　Buffalo個人用NAS 実質4TB　追加<br>
　　UPS無停電電源追加　正弦波　サージ<br>
2025/4からの環境<br>
　　TourBoxNEO追加 左手用デバイス<br>
　　https://www.tourboxtech.com/jp/<br>
2025/3/1からの環境<br>
　一世代前のIntelCPU 20コア 28スレッド<br>
　　GeForce RTX 4070 12GB<br>
　　DDR5-6000 64GB RAM(2025/3/21)<br>
　　SSD OS用:1TB, PG用:1TB, 保存用:1TB<br>
　　Sony GameController DualSense<br>
2025/2/28までの環境<br>
　古めの８コアIntelマシン<br>
　　GeForce RTX 2080 8GB<br>
　　128GB RAM<br>
　　1T SSD<br>
<br>
<br>
# 設定(ビデオカード)<br>
![Fig.Settings01](ScreenShots/Settings_NVIDIA_App_20260606.png "設定01")<br>
Fig.Settings of NVIDIA App (Select Native as upper fig so faster display.)
<br>
<br>
# Description
[Description at OchakoLAB](https://ochakkolab.jp/LABMenu/AdditiveIK.html "Desc-1")<br><br>
[Technical Specs 2024/08/18](https://ochakkolab.jp/diary_win.html#AdditiveIK_2024_08_18 "Desc-2")<br>
<br>
# Explaining Movie
[Movie About New Feature](https://youtu.be/oKGY62YosSg "About New Feature1")<br>

[モーキャプ編集+fbxカメラ編集 2024/06/09](https://youtu.be/_G4wev5w-4g "Usage example4")<br>

[空の色は何色ですか？ 2024/06/17](https://youtu.be/0LkwVw9eubg "Usage example5")<br>

[fbxカメラ基本編集機能の修正と確認 2024/08/02](https://youtu.be/rb1UI_p5Acc "Usage example7")<br>

[カメラがくるっと周った後の編集について 2024/08/18](https://youtu.be/VrAYFkpyVwc "Usage example8")<br>

[OXの風景 2024/08/26](https://youtu.be/HZxVflJui40 "Usage example9")<br>

[MOA2.0 2025/01/13](https://youtu.be/GFEmF8dnV_M "Usage example12")<br>

[FootRigの曲げ具合調整パラメータ 2025/10/12](https://youtu.be/tSSufCXFsdk "Usage example15")<br>

[モデルをカメラの子供に設定 2025/11/29](https://youtu.be/PL3fJrAVSS0 "Usage example16")<br>

[【観測者が】４次元RefPosボクサー【ダークマター】 2026/05/10](https://youtu.be/AIgPOpzXTtU "Usage example17")<br>

[残像Num散スプライト 2026/07/04](https://youtube.com/shorts/c7OSH06_S1c "Usage example18")<br>
<br>

# Site
[OchakkoLAB](https://ochakkolab.jp/ "OchakkoLAB")
<br>
<br>
メール：info@ochakkolab.jp<br>
Author: おちゃっこ@おちゃっこLAB<br>
<br>
<br>
# Special thunks<br>
　Test/1_MOA_B2フォルダのサンプルのB2.fbxは、ぼおんさん著作のbucho.sigファイルをfbxにしたものです。<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>