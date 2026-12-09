#pragma once
#include<iostream>
#include<vector>
#include<map>
#include"speaker.h"  
#include<algorithm>
#include<deque>
#include<functional>
#include<numeric>
#include<string>
#include<fstream>
#include<ctime>
#include<cstdlib>
using namespace std;
class SpeechManager
{
public:
	SpeechManager();
	void show_Menu();
	void exitSystem();
	void initSpeech();
	void createSpeaker();
	void startSpeech();
	void speechDraw();
	void speechContest();
	void showScore();
	void saveRecord();
	void loadRecord();
	void showRecord();
	void clearRecord();
	~SpeechManager();
private:
	bool fileIsEmpty;
	map<int, vector<string>>m_Record;//存放往期每一届的获奖名单，容器里降序依次存放 选手编号 成绩 
public:
	vector<int>v1;//升序放编号
	vector<int>v2;// 按成绩降序存放晋级者的编号
	vector<int>vVictory;//按成绩降序存放获胜者的编号
	map<int, Speaker>m_Speaker;  //按编号升序存放 （数据对（1、，2））1、编号 2、选手对象（ 包含 姓名 两轮成绩的数组）
	int m_Index;
};