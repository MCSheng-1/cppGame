#include<bits/stdc++.h>
#include<windows.h> 
#include<conio.h> 

using namespace std;
typedef long long ll;
typedef string str;
typedef char ch;

const string version = "1.4";

void re()
{
	system("cls");
	system("color 0F");
}

void LunchShow(string s)
{
	cout<<"Waiting...\n";
	for(int i=1;i<=10;i++)
	{
		Sleep(100);
		system("color 0C");
		cout<<"■";
	}
	system("color 0A");
	cout<<"\n成功启动 "<<s<<"\n";
	Sleep(3000);
}

namespace SaoLei
{
	const int dx[] = {0,0,1,-1,1,1,-1,-1};
	const int dy[] = {1,-1,0,0,-1,1,1,-1};
	bool gui = 0;//作弊
	void back_hall();
	void gof(int &x,int &y,int m,int step)
	{
		if(y+step > m) x++,y = 1;
		else y++;
	}
	void game(int h,int l,int op)
	{
		//注意代码下标是1-based(作者不习惯0-based)
		system("cls");
		system("color 0F");
		if(gui) cout<<"您已开启作弊模式\n";
		else cout<<"您未开启作弊模式\n";
		vector<vector<bool> > lei(h+5,vector<bool>(l+5,0)); //每个点是否是雷
		vector<vector<int> > type(h+5,vector<int>(l+5,-1)); //每个点类型（-1是未探索，-2是插旗，-3是问号，其他数字是雷数）
		//初始化
		vector<int> idx(h*l);
		for(int i=0;i<h*l;i++) idx[i] = i;
		random_shuffle(idx.begin(),idx.end());
		for(int i=0;i<op;i++)
		{
			int id = idx[i];
			int x = id/l + 1;
			int y = id%l + 1;
			lei[x][y] = 1;
		}
		Sleep(1000);
		while(1)
		{
			//break;
			system("cls");
			int cnt = 0;
			if(gui)
			{
				for(int i=1;i<=h;i++)
				{
					for(int j=1;j<=l;j++)
					{
						cout<<lei[i][j]<<' ';
					}
					cout<<'\n';
				}
				cout<<'\n';
			}
			for(int i=1;i<=h;i++)
			{
				for(int j=1;j<=l;j++)
				{
					if(type[i][j] == -1) cout<<". ";
					else if(type[i][j] == -2) cout<<"f ";
					else if(type[i][j] == -3) cout<<"? ";
					else 
					{
						cnt++;
						cout<<type[i][j]<<' ';
					}
				}
				cout<<'\n';
			}
			if(cnt == h*l-op) break;
			cout<<"选择您的操作\n";
			cout<<"下文提到的坐标是行、列(不是平面直角坐标系)\n";
			cout<<"如，第一行第三列输入1 3\n";
			cout<<"输入0返回主大厅\n";
			cout<<"输入1和坐标探索这个格子\n";
			cout<<"输入2和坐标给这个格子插旗\n";
			cout<<"输入3和坐标给这个格子标问号\n";
			int czs,x,y;
			cin>>czs;
			if(czs == 0) return;
			cin>>x>>y;
			if(x > h || x < 1 || y > l || y < 1 || czs > 3 || czs < 0) 
			{
				cout<<"输入的什么玩意！";
				Sleep(1000);
				continue;
			}
			if(czs == 1)
			{
				if(lei[x][y])
				{
					cout<<"踩雷啦!";
					system("color 0C");
					system("Pause");
					system("cls");
					cout<<"l是雷\n\n";
					for(int i=1;i<=h;i++)
					{
						for(int j=1;j<=l;j++)
						{
							if(lei[i][j] == 1) cout<<"l ";
							else if(type[i][j] == -1) cout<<". ";
							else if(type[i][j] == -2) cout<<"f ";
							else if(type[i][j] == -3) cout<<"? ";
							else cout<<type[i][j]<<' ';
						}
						cout<<'\n';
					}
					system("Pause");
					return;
				}
				else
				{
					type[x][y] = 0;
					for(int i=0;i<8;i++)
					{
						int cx = x+dx[i],cy = y+dy[i];
						if(cx < 1 || cx > h || cy < 1 || cy > l) continue;
						type[x][y] += lei[cx][cy];
					}
					if(type[x][y] == 0)
					{
						//BFS
						queue<pair<int,int>> q;
						q.push({x,y});
						while(!q.empty())
						{
							auto f = q.front();
							q.pop();
							int ax=f.first,ay=f.second;
							if(type[ax][ay] > 0) continue;
							for(int i=0;i<8;i++)
							{
								int tx=ax+dx[i];
								int ty=ay+dy[i];
								if(tx<1||tx>h||ty<1||ty>l) continue;
								if(type[tx][ty] > -1) continue;
								type[tx][ty] = 0;
								for(int i=0;i<8;i++)
								{
									int cx = tx+dx[i],cy = ty+dy[i];
									if(cx < 1 || cx > h || cy < 1 || cy > l) continue;
									type[tx][ty] += lei[cx][cy];
								}
								q.push({tx,ty});
							}
						}
					}
				}
			}
			else if(czs == 2 || czs == 3) type[x][y] = -czs;
		}
		cout<<"恭喜您赢了\n";
		system("color 0A"); // 0A
		Sleep(8000);
	}
	int run()
	{
		srand(unsigned(time(0)));
		back_hall();
		return 0;
	}
	void back_hall()
	{
		re();
		while(1)
		{
			re();
			cout<<"---欢迎来到扫雷---\n";
			cout<<"按0返回主大厅\n";
			cout<<"按1开始简单模式\n";
			cout<<"按2开始普通模式\n";
			cout<<"按3开始困难模式\n";
			cout<<"按4开关作弊\n";
			cout<<"按5自定义难度\n";
			int czs = _getch();
			if(czs == 0 || czs == 224) _getch();
			else if(czs == '0') return;
			else if(czs == '1') game(8,8,8);
			else if(czs == '2') game(20,20,40);
			else if(czs == '3') game(65,65,300);
			else if(czs == '4') gui = !gui;
			else if(czs == '5')
			{
				cout<<"\n\n输入行、列、雷数量\n";
				cout<<"2<=行<=500,2<=列<=500,1<=雷<行*列\n";
				ll h,l,lei;
				cin>>h>>l>>lei;
				if(!(h >= 2 && h <= 500) || !(l >= 2 && l <= 500) || !(lei >= 1 && lei <= h*l))  
				{
					cout<<"输入无效！\n";
					system("Pause");
				}
				else game(h,l,lei);
			}
			else 
			{
				cout<<"输入无效！\n";
				system("Pause");
			}
		}
	}
}

namespace ChineseChess
{
	const int maxn = 10+1;
	map<string,vector<int> > dx,dy,ox,oy; //d:移动,o:限制
	struct A{
		str name = "";
		int group = 2; //阵营 黑0 红1 
	};
	struct B{
		int a,b,c,d;
	};
	vector<vector<A> > s(maxn,vector<A>(maxn));
	void SetColor(int color) 
	{
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hConsole, color);
	}
	void csh()
	{
		dx["马"] = {2,1,-1,-2,-2,-1,1,2};
		dy["马"] = {1,2,2,1,-1,-2,-2,-1}; 
		dx["象"] = {-2,2,2,-2};
		dy["象"] = {2,-2,2,-2};
		dx["将"] = {0,0,1,-1};
		dy["将"] = {1,-1,0,0};
		//象和马特别注意有移动限制，下列是限制(下标相对应)
		ox["马"] = {1,0,0,-1,0,0,0,1};
		oy["马"] = {0,1,1,0,-1,-1,-1,0}; 
		ox["象"] = dx["士"] = {-1,1,1,-1};
		oy["象"] = dy["士"] = {1,-1,1,-1};
		//有趣的是，象眼和士的移动方法相符，士可以使用oxx,oxy
		//另一点，兵过河后可以使用将的dx[0]~dx[2]
		for(int i=1;i<=10;i++)
		{
			for(int j=1;j<=9;j++)
			{
				s[i][j].name = " .";
				s[i][j].group = 2;
			}
		}
		for(int i=1;i<=10;i+=9)
		{
			s[i][1].name = s[i][9].name = "车";
			s[i][2].name = s[i][8].name = "马";
			s[i][3].name = s[i][7].name = "象";
			s[i][4].name = s[i][6].name = "士";
			s[i][5].name = "将"; 
			for(int j=1;j<=9;j++) s[i][j].group = (i != 1);
		}
		s[3][2].name = s[3][8].name = "炮";
		s[3][2].group = s[3][8].group = 0;
		s[8][2].name = s[8][8].name = "炮";
		s[8][2].group = s[8][8].group = 1;
		for(int i=4;i<=7;i+=3) 
		{
			for(int j=1;j<=9;j+=2)
			{
				s[i][j].name = "兵";
				s[i][j].group = (i != 4);
			}
		}
	}
	void print(int g)
	{ 
		cout<<"   ";
		for(int i=1;i<=9;i++) cout<<i<<"  ";
		cout<<'\n';
		for(int i=1;i<=5;i++)
		{
			cout<<" "<<i<<" ";
			for(int j=1;j<=9;j++)
			{
				if(s[i][j].group == 1) SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
				cout<<s[i][j].name<<" ";
				if(s[i][j].group == 1) SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			}
			cout<<'\n';
		}
		cout<<"\n       ---楚河 汉界---    \n";
		for(int i=6;i<=10;i++)
		{
			if(i <= 9) cout<<" "<<i<<" ";
			else cout<<"10 ";
			for(int j=1;j<=9;j++)
			{
				if(s[i][j].group == 1) SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
				cout<<s[i][j].name<<" ";
				if(s[i][j].group == 1) SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			}
			cout<<'\n';
		}
	}
	bool okmove(int xa,int ya,int xb,int yb,int g) //0:移动&吃子 1:吃子
	{
		//代码复杂的部分
		if(xa == xb && ya == yb) return 0; //不可走无用棋
		if(s[xb][yb].group == g) return 0; //不可以内乱
		if(s[xa][ya].group != g) return 0; //不可以动别人棋子
		if(xb > 10 || yb > 9 || xb < 1 || yb < 1) return 0;
		if(xa > 10 || ya > 9 || xa < 1 || ya < 1) return 0;
		if(s[xa][ya].name != "车" && s[xa][ya].name != "兵" && s[xa][ya].name != "炮")
		{
			int ok1 = -1;
			for(int i=0;i<dx[s[xa][ya].name].size();i++)
			{
				int cx = xa + dx[s[xa][ya].name][i],cy = ya+dy[s[xa][ya].name][i];
				if(cx == xb && cy == yb) 
				{
					ok1 = i;
					break;
				}
			}
			if(ok1 == -1) return 0;
			if(s[xa][ya].name == "马" || s[xa][ya].name == "象")
			{
				int cx = xa + ox[s[xa][ya].name][ok1],cy = ya+oy[s[xa][ya].name][ok1];
				if(s[xa][ya].name == "象" && xb <= 5) return 0;
				if(s[cx][cy].name != " .") return 0;
			}
			else if(s[xa][ya].name == "将" || s[xa][ya].name == "士")
			{
				//王不见王在is_major里
				//不能走出九宫格
				if(xb < 8 || yb < 4 || yb > 6) return 0;
			}
		}
		else if(s[xa][ya].name == "车")
		{
			bool zl = (xa == xb);
			bool sl = (ya == yb);
			if(zl+sl != 1) return 0;
			if(zl) for(int i=xa+1;i<xb;i+=(xa < xb ? 1 : -1)) if(s[i][ya].name != " .") return 0;
				else for(int i=ya+1;i<yb;i+=(ya < yb ? 1 : -1)) if(s[xa][i].name != " .") return 0;
		}
					else if(s[xa][ya].name == "兵")
					{
						if(xb > xa) return 0;
						if(xb > 5 && ya != yb) return 0; 
						if(xa <= 5)
						{
							if(abs(ya-yb) != 1) return 0;
						}
						if(xb > 5 && xa-xb != 1) return 0;
					}
		else if(s[xa][ya].name == "炮")
		{
			if(xa != xb && ya != yb) return 0;  
			int cnt = 0;
			int dxd = (xb > xa) ? 1 : (xb < xa) ? -1 : 0;
			int dyd = (yb > ya) ? 1 : (yb < ya) ? -1 : 0;
			int cx = xa + dxd;
			int cy = ya + dyd;
			// 计算中间有多少棋子
			while(cx != xb || cy != yb)
			{
				if(s[cx][cy].name != " .") cnt++;
				cx += dxd;
				cy += dyd;
			}
			if(s[xb][yb].name != " .")
			{
				if(cnt != 1 || s[xb][yb].group == g) return 0;
			}
			else if(cnt != 0) return 0;
		}
		return 1;
	}
	bool is_major(int g)
	{
		//核心函数：有没有被将军
		int x,y;
		for(int i=8;i<=10;i++)
		{
			for(int j=4;j<=6;j++)
			{
				if(s[i][j].name == "将")
				{
					x = i;
					y = j;
					break;
				}
			}
		}
		for(int i=1;i<=10;i++)
		{
			for(int j=1;j<=9;j++)
			{
				if(s[i][j].group != g)
				{
					if(s[i][j].name != " ." && okmove(i,j,x,y,!g)) 
					{
						return 1;
					}
				}
			}
		}
		for(int i=1;i<=3;i++)
		{
			for(int j=4;j<=6;j++)
			{
				if(s[i][j].name == "将")
				{ 
					//王不见王
					if(j == y)
					{
						bool si = 0;
						for(int k=i+1;k<x;k++)
						{
							if(s[k][j].name != " .") si = 1;
						}
						if(!si) return 1;
					}
					break;
				}
			}
		}
		return 0;
	}
	bool kill(int g)
	{
		if(!is_major(g)) return 0;
		//第一步：找到王在哪
		int x,y;
		for(int i=8;i<=10;i++)
		{
			for(int j=4;j<=6;j++)
			{
				if(s[i][j].name == "将")
				{
					x = i;
					y = j;
					break;
				}
			}
		}
		//第二步：逐个棋子逐步尝试
		//省代码行数的方法是四层循环
		for(int i=1;i<=10;i++)
		{
			for(int j=1;j<=9;j++)
			{
				if(s[i][j].group == g)
				{
					for(int i0=1;i0<=10;i0++)
					{
						for(int j0=1;j0<=9;j0++)
						{
							if(okmove(i,j,i0,j0,g))
							{
								if(!is_major(g)) //解将了
								{
									return 0;
								}
							}
						}
					}
				}
			}
		}
		return 1;
	}
	vector<B> step;
	int g = 1;
	void read(vector<B> &C)
	{
		csh();
		for(B x : C)
		{
			g = !g;
			int xa = x.a,ya = x.b,xb = x.c,yb = x.d;
			step.push_back({xa,ya,xb,yb});
			s[xb][yb].name = s[xa][ya].name;
			s[xb][yb].group = s[xa][ya].group;
			s[xa][ya].name = " .";
			s[xa][ya].group = 2;
			for(int i=1;i<=5;i++) swap(s[i],s[11-i]); //翻转棋盘
		}
	}
	void run()
	{
		g = 1;
		csh();
		cout<<"你要读档吗\n是的话请按1\n";
		int rea = _getch();
		if(rea == '1')
		{
			cout<<"粘贴存档:\n";
			cout<<"特别提醒：粘贴合法存档，享受美好游戏。下次导出会继承本次存档\n";
			int n;
			cin>>n;
			vector<B> xo(n);
			for(int i=0;i<n;i++)
			{
				cin>>xo[i].a>>xo[i].b>>xo[i].c>>xo[i].d;
			}
			read(xo);
		}
		system("cls");
		while(1)
		{
			print(g);
			if(is_major(g))
			{
				cout<<"\n\n 将           军";
			}
			cout<<"\n\n";
			if(!g) cout<<"黑";
			else cout<<"红";
			cout<<"\n";
			cout<<"你要怎么走：(输入格式-> 原坐标 要移动到的坐标 坐标从左上角(1,1)算起)\n导出存档请输入0 0 0 0,悔棋输入1 1 1 1,返回主大厅输入-1 -1 -1 -1\n";
			int xa,ya,xb,yb;
			cin>>xa>>ya>>xb>>yb;
			if(xa == -1 && ya == -1 && xb == -1 && yb == -1) return; // 回到大厅
			bool hq = 0;
			while(!okmove(xa,ya,xb,yb,g)) //没有完善送将机制
			{			
				if(xa == 0 && ya == 0 && xb == 0 && yb == 0)
				{
					cout<<"\n\n";
					cout<<step.size()<<'\n';
					for(B x : step)
					{
						cout<<x.a<<" "<<x.b<<" "<<x.c<<" "<<x.d<<"\n";
					}
					cout<<"\n直接全部复制上列数组即可\n";
					system("Pause"); 
					cout<<"\n现在请继续走: ";
				}
				else if(xa == 1 && ya == 1 && xb == 1 && yb == 1)
				{
					if(step.size() == 0)
					{
						cout<<"没有移动过，悔棋不合法\n";
					}
					else
					{
						step.pop_back();
						read(step);
						hq = 1;
						break;
					}
				}
				else cout<<"移动不合法\n";
				cin>>xa>>ya>>xb>>yb; 
				if(xa == -1 && ya == -1 && xb == -1 && yb == -1) return;
			}
			if(kill(!g))
			{
				if(g) cout<<"黑";
				else cout<<"红";
				cout<<"方被将死!!! 游戏结束\n";
				system("pause");
				return;
			}
			if(!hq)
			{
				step.push_back({xa,ya,xb,yb});
				s[xb][yb].name = s[xa][ya].name;
				s[xb][yb].group = s[xa][ya].group;
				s[xa][ya].name = " .";
				s[xa][ya].group = 2;
				for(int i=1;i<=5;i++) swap(s[i],s[11-i]); //翻转棋盘
			}
			system("cls");
		} 
	}
}

namespace DouDiZhu
{
	struct Card
	{
		string name;
		int id = 0;
		bool operator == (const Card& o) const 
		{
			return name == o.name && id == o.id;
		}
	};
	
	vector<vector<Card>> f(5, vector<Card>(25));
	vector<Card> gived,np; //np：现在的牌
	int pid,lid,idx,nid,pcnt; //玩家编号 地主编号 发牌发到哪 当前轮到谁 空场数量
	map<string,int> cardn;
	bool found = 0; //AI出牌能不能出
	int lastp = 0; //最后一个出牌的人
	bool cmp1(const Card &x,const Card &y)
	{
		return x.id < y.id;
	}
	int realsize(vector<Card> &a)
	{
		int cnt = 0;
		for(auto &c : a) if(c.id != 0) cnt++;
		return cnt;
	}
	int Cardso(vector<Card> a)
	{
		//估手牌价值
		int score = 0;
		map<int,int> cnt;
		for(int i=1;i<=realsize(a);i++) if(a[i].id != 0) cnt[a[i].id]++;
		if(cnt[15] > 0) score += 10;
		if(cnt[14] > 0) score += 7;
		score += cnt[13]*3;
		score += cnt[12]*2;
		score += cnt[11]*1;
		int scnt = 0;
		for(auto x : cnt)
		{
			int i1 = x.first,i2 = x.second;
			if(i2 == 4) score += 8;
			if(i2 == 3) score += 2;
			if(i2 == 2) score += 1;
			if(i2 == 1 && i1 <= 13) scnt++;
		}
		if(scnt > 5) score -= 5;
		return score;
	}
	int cntCard(vector<Card> &a,Card x)
	{
		int cnt = 0;
		for(auto c : a) if(c == x) cnt++;
		return cnt;
	}
	void eraseCard(vector<Card> &a,int pos1,int cnt)
	{
		while(cnt--) a.erase(a.begin()+pos1);
	}
	int findc(vector<Card> &a,int type,int minval,int exid = 0) //exid:排除某个牌。默认0 type:找单，双，三还是炸
	{
		for(int i=1;i<=realsize(a);i++)
		{
			if(a[i].id == 0) continue;
			if(a[i].id <= minval) continue;
			if(exid != 0 && a[i].id == exid) continue;
			if(cntCard(a,a[i]) == type) return i;
		}
		return 0;
	}
	bool islian(vector<Card> &a,int mlen)
	{
		set<int> s;
		for(auto c : a)
		{
			if(c.id >= 13) return 0;//2 小 大
			s.insert(c.id);
		}
		if(s.size() < mlen) return 0;
		vector<int> v(s.begin(),s.end());
		for(int i=1;i<v.size();i++) if(v[i] != v[i-1]+1) return 0;
		return 1;
	}
	bool cmplian(vector<Card> last,vector<Card> now)
	{
		if(last.size() != now.size()) return 0;
		return now.back().id > last.back().id;
	}
	int findlian(vector<Card> &a,int k,int x) //找连续k组，每组x张，返回第一个的下标。-1表示找不到
	{
		map<int,int> cnt;
		for(int i=1;i<realsize(a);i++) if(a[i].id != 0) cnt[a[i].id]++;
		vector<int> ca;
		for(auto &[id,num] : cnt) if(num >= x) ca.push_back(id);
		if(ca.size() < k) return -1;
		for(int i=0;i+k-1<ca.size();i++)
		{
			vector<Card> tmp;
			for(int j=0;j<k;j++) tmp.push_back({"",ca[i+j]});
			if(islian(tmp,k)) return ca[i];
		}
		return -1;
	}
	bool allcount(map<int,int> &cnt,int target)
	{
		for(auto& [id,num] : cnt) if(num != target) return 0;
		return 1;
	}
	vector<Card> findliangroup(vector<Card> &a,int k,int x)
	{
		vector<Card> result;
		int start = findlian(a,k,x);
		if(start == -1) return result;	
		for(int i=0;i<k;i++) 
		{
			int id = start + i;
			int need = x;
			for(int j=1;j<=realsize(a);j++) 
			{
				if(a[j].id == id) 
				{
					result.push_back(a[j]);
					need--;
					if(need == 0) break;
				}
			}
		}
		return result;
	}
	void init()
	{
		for(int i=1;i<=3;i++) for(int j=0;j<25;j++) f[i][j] = {"", 0};
		gived.clear();   
		idx = lid = pcnt = lastp = 0;        
		for(int i=0;i<=3;i++)
		{
			for(int j=1;j<=8;j++) gived.push_back({to_string(j+2),j});
			gived.push_back({"J",9});
			gived.push_back({"Q",10});
			gived.push_back({"K",11});
			gived.push_back({"A",12});
			gived.push_back({"2",13});
		}
		gived.push_back({"小Joker",14});
		gived.push_back({"大Joker",15});
		for(int i=3;i<=10;i++) cardn[to_string(i)] = i-2;
		cardn["J"] = 9;
		cardn["Q"] = 10;
		cardn["K"] = 11;
		cardn["A"] = 12;
		cardn["2"] = 13;
		cardn["小Joker"] = 14;
		cardn["大Joker"] = 15;
	}
	void givec(vector<Card> &a)
	{
		for(int i=1;i<=17;i++) a[i] = gived[idx++];
		sort(a.begin()+1,a.begin()+18,cmp1);
	}
	void checkpai(int pid,int len)
	{
		cout<<"手牌:\n";
		for(int i=1;i<=len;i++) cout<<f[pid][i].name<<" ";
		cout<<'\n';
		system("Pause");
		re();
	}
	int gettype(vector<Card> &a);
	int getval(vector<Card> &a);
	void outcards(int nid,const vector<Card>& a);
	void outlian(int nid,int len,int grouplen)
	{
		vector<Card> cards = findliangroup(f[nid], len, grouplen);
		if(!cards.empty() && cmplian(np, cards)) 
		{
			outcards(nid, cards);
			found = 1;
		}
	}
	void out3(int nid,int tpos,int epos,bool ispair)
	{
		//更适合三带体质宝宝饮用
		vector<Card> cards;
		// 三张
		cards.push_back(f[nid][tpos]);
		cards.push_back(f[nid][tpos+1]);
		cards.push_back(f[nid][tpos+2]);	
		if(ispair)  
		{
			cards.push_back(f[nid][epos]);
			cards.push_back(f[nid][epos+1]);
		}
		else cards.push_back(f[nid][epos]);
		outcards(nid,cards);
	}
	void AI_conservative(int nid) //保守AI
	{
		/*
		0是不行
		1是单张
		2是对子
		3是王炸
		4是炸弹
		5是三带一
		6是三带二
		*/
		cout<<"AI"<<nid<<"思考中.....\n";
		Sleep(800);
		found = 0;
		if(!np.empty())
		{
			int ltype = gettype(np),lval = getval(np);
			if(ltype == 1)
			{
				//单张
				int pos = findc(f[nid],1,lval);
				if(pos) outcards(nid,{f[nid][pos]});
			}
			else if(ltype == 2)
			{
				//对子
				int pos = findc(f[nid],2,lval);
				if(pos) outcards(nid,{f[nid][pos],f[nid][pos+1]});
			}
			else if(ltype == 3)
			{
				//王炸炸不过
			}
			else if(ltype == 4)
			{
				//炸死他！
				int pos = findc(f[nid],4,lval);
				if(pos) outcards(nid,{f[nid][pos],f[nid][pos+1],f[nid][pos+2],f[nid][pos+3]});
				else
				{
					//找王炸
					bool xw = 0,dw = 0;
					for(auto c : f[nid])
					{
						if(c.id == 14) xw = 1;
						if(c.id == 15) dw = 1;
					}
					if(xw && dw) outcards(nid,{{"小Joker",14},{"大Joker",15}});
				}
			}
			else if(ltype == 5 || ltype == 6)			
			{
				//三带
				int tpos = findc(f[nid],3,lval);
				if(tpos)
				{
					int tid = f[nid][tpos].id;
					if(ltype == 5)
					{
						int spos = findc(f[nid],1,0,tid);
						if(spos) out3(nid,tpos,spos,0);
					}
					else
					{
						int ppos = findc(f[nid],2,0,tid);
						if(ppos) out3(nid,tpos,ppos,1);
					}
				}
			}
			else if(ltype == 7)
			{
				outlian(nid, np.size(), 1);
			}
			else if(ltype == 8)
			{
				outlian(nid,  np.size()/2, 2);
			}
			else if(ltype == 9)  
			{
				outlian(nid, np.size()/3, 3);
			}
			if(!found)
			{
				bool xw = 0,dw = 0,zha = 0;
				Card tmp;
				for(auto c : f[nid])
				{
					if(cntCard(f[nid],c) == 4 && c.id > lval) 
					{
						zha = 1;
						tmp = c;
						break;
					}
					if(c.id == 14) xw = 1;
					if(c.id == 15) dw = 1;
				}
				if(xw && dw && realsize(f[nid]) <= 10) outcards(nid,{{"小Joker",14},{"大Joker",15}});
				else if(zha && realsize(f[nid]) <= 10) outcards(nid,{tmp,tmp,tmp,tmp});
				else
				{
					cout<<"AI不要"<<'\n';
					pcnt++;
				}
			}
		}
		else
		{
			//找对子
			int pairPos = findc(f[nid],2,0);
			if(pairPos) outcards(nid,{f[nid][pairPos],f[nid][pairPos+1]});
			else
			{
				//没有就出单
				for(int i=1;i<=realsize(f[nid]);i++)
				{
					if(f[nid][i].id != 0) 
					{
						outcards(nid,{f[nid][i]});
						break;
					}
				}
			}
		}
		cout<<"\nAI"<<nid<<"还有"<<realsize(f[nid])<<"张牌\n";
		system("Pause");
	}
	void dizhu()
	{
		cout<<"\n               叫地主 \n";
		int mxs = 0;
		for(int wid=1;wid<=3;wid++)
		{
			int power = Cardso(f[wid]);
			int call = 0;
			if(wid == pid)
			{
				cout<<"选择叫多少分，0不叫\n";
				int czs = 0;
				while(czs < '0' || czs > '9') czs = _getch();
				call = czs - '0';
			}
			else
			{
				if(power >= 30) call = 3;
				else if(power >= 25) call = 2;
				else if(power >= 20) call = 1;
				else if(power >= 15 && rand()%100 < 30) call = 1; //30%
				else call = 0;
				if(call > 0) cout<<"AI"<<wid<<"叫"<<call<<"分\n";
				else cout<<"AI"<<wid<<"不叫\n";
			}
			if(call > mxs)
			{
				mxs = call;
				lid = wid;
				cout<<"当前地主"<<lid<<"("<<mxs<<"分)\n";
			}
		}
		if(lid == 0) 
		{
			cout<<"没人叫，玩家自己重开游戏\n";
			return;
		}
		cout<<"玩家"<<lid<<"拿到地主\n";
		cout<<"地主牌:\n";
		for(int i=18;i<=20;i++) 
		{
			cout<<gived[idx].name<<" ";
			f[lid][i] = gived[idx++];
		}
		cout<<'\n';
		if(pid == lid) checkpai(pid,20);
		sort(f[lid].begin()+1,f[lid].begin()+21,cmp1);
		system("Pause");
		re();
	}
	bool can_out(vector<Card> &a)
	{
		//出牌合法性
		int type = gettype(a);
		if(type == 0)
		{
			cout<<"牌型错误或不支持\n";
			return 0;
		}
		if(np.empty()) return 1;
		int type_ = gettype(np);
		int val_ = getval(np);
		int pval = getval(a);
		if(type == 3) return 1;  // 王炸
		else if(type == 4) 
		{
			if(type_ == 4) return pval > val_;
			return type_ != 3;
		}
		else if(type == type_) 
		{
			if(pval > val_) return 1;
			else cout<<"压不过\n";
		}
		else cout<<"牌型不符\n";
		return 0;
	}
	void game()
	{
		//正片开始
		np.clear();
		int nid = lid;
		while(1)
		{
			re();
			string s;
			if(nid == pid)
			{
				while(1)
				{
					re();
					vector<Card> outc;
					if(!np.empty())
					{
						cout<<"上个出牌的是"<<lastp<<'\n';
						cout<<"出的牌:\n";
						if(!np.empty()) for(auto c : np) cout<<c.name<<" ";
						else cout<<"空场\n";
						cout<<"\n现在到你出牌\n";
					}
					cout<<"这是你的牌:\n";
					for(auto &c : f[nid]) cout<<c.name<<" ";
					cout<<"\n出牌，输入牌组的字符串，小王输入 小Joker，大王亦是\n不要乱输，程序出错不负责\n输入0结束出牌, 输入-1回到主大厅\n";
					while(cin>>s && s != "0" && s != "-1") outc.push_back({s,cardn[s]});
					if(s == "-1") return;
					if(outc.empty())
					{
						if(np.empty())
						{
							cout<<"空场你还过，爱打不打\n";
							system("Pause");
							continue;
						}
						cout<<"过\n";
						pcnt++;
						system("Pause");
						break;
					}
					else 
					{
						if(can_out(outc))
						{
							bool has = 1;
							for(auto c : outc)
							{
								auto it = find(f[nid].begin(),f[nid].end(),c);
								if(it == f[nid].end())
								{
									cout<<"有些牌你没有\n";
									has = 0;
									system("Pause");
									break;
								}
							}
							if(has == 0) continue;
							for(auto c : outc)
							{
								auto it = find(f[nid].begin(),f[nid].end(),c);
								f[nid].erase(it);
							}
							np = outc;
							pcnt = 0;
							lastp = nid;
							cout<<"出牌成功！\n";
							system("Pause");
							break;
						}
						else
						{
							cout<<"不能这样出，重来\n";
							system("pause");
						}
					}
				}
			}
			else AI_conservative(nid);
			if(pcnt >= 2)
			{
				cout<<"\n农民/地主不要，新一轮开始\n";
				np.clear();
				pcnt = 0;
				system("Pause");
			}
			if(realsize(f[nid]) == 0) 
			{
				cout<<nid<<"获胜!\n";
				system("Pause");
				return;
			}
			nid++;
			if(nid == 4) nid = 1;
		}
	}
	int run()
	{
		re();
		init();
		srand(unsigned(time(0)));
		random_shuffle(gived.begin(), gived.end());
		cout<<"您要几号玩家？按1~3，将按大小顺序轮流出牌，号小的用户先叫地主。\n";
		int czs = 0;
		while(czs < '1' || czs > '3') czs = _getch();
		pid = czs - '0';
		givec(f[1]);
		givec(f[2]);
		givec(f[3]);
		checkpai(pid,17);
		dizhu();
		if(lid == 0) return 0;
		game();
		return 0;
	}
	void outcards(int nid,const vector<Card> &a)
	{
		for(auto c : a)
		{
			auto it = find(f[nid].begin(),f[nid].end(),c);
			if(it != f[nid].end()) f[nid].erase(it);
		}
		np = a;
		pcnt = 0;
		found = 1;
		cout<<"AI出";
		for(auto c : a) cout<<c.name<<" ";
		cout<<'\n';
		lastp = nid; 
	}
	int gettype(vector<Card> &a)
	{
		/*
		0是不行
		1是单张
		2是对子
		3是王炸
		4是炸弹
		5是三带一
		6是三带二
		7是顺子
		8是连对
		9是飞机
		*/
		int n = a.size();
		map<int,int> cnt;
		for(auto &c : a) cnt[c.id]++;
		if(n == 1) return 1;
		if(n == 2)
		{
			if(a[0].id == a[1].id) return 2;
			if(cnt[14] && cnt[15]) return 3;
		}
		if(n == 4) 
		{
			for(auto x : cnt)
			{
				int tmp = x.second;
				if(tmp == 4) return 4;
				if(tmp == 3) return 5;
			}
		}
		if(n == 5) 
		{
			bool f1 = 0,f2 = 0;
			for(auto x : cnt)
			{
				int tmp = x.second;
				if(tmp == 2) f1 = 1;
				if(tmp == 3) f2 = 1;
			}
			if(f1 && f2) return 6;
		}
		//三大魔鬼来了：顺子，连对，飞机
		if(n >= 5 && allcount(cnt, 1) && islian(a,n)) return 7;
		if(n >= 6 && n % 2 == 0 && allcount(cnt, 2) && islian(a, n/2)) return 8;
		if(n >= 9 && n % 3 == 0 && allcount(cnt, 3) && islian(a, n/3)) return 9;
		return 0;
	}
	int getval(vector<Card> &a)
	{
		map<int,int> cnt;
		for(auto c : a) cnt[c.id]++;
		int mxnum = 0,key = 0;
		for(auto c : cnt)
		{
			int id = c.first,num = c.second;
			if(num > mxnum)
			{
				mxnum = num;
				key = id;
			}
		}
		return key;
	}
}

int main()
{
	srand(unsigned(time(0)));
	while(1)
	{
		system("cls");
		system("color 0F");
		cout<<"———欢迎来到游戏大厅———\n";
		cout<<"按下数字键即可操作\n";
		cout<<"1. 玩扫雷\n";
		cout<<"2. 玩斗地主\n";
		cout<<"3. 玩中国象棋\n";
		cout<<"4. 关于\n";
		cout<<"——————————————\n";
		int czs = _getch();                
		if(czs == 0 || czs == 224) _getch();
		else if(czs == '1')
		{
			LunchShow("扫雷");
			SaoLei::run();
		}
		else if(czs == '2')
		{
			LunchShow("斗地主");
			DouDiZhu::run();
		}
		else if(czs == '3')
		{
			LunchShow("中国象棋");
			ChineseChess::run();
		}
		else if(czs == '4')
		{
			cout<<"版权所有 马诚晟\n";
			cout<<"本游戏仅供娱乐，禁止用于商业牟利用途\n";
			cout<<"版本号: "<<version<<"\n";
			cout<<"Gitee仓库链接: https://gitee.com/machengsheng/mcs_cpp-game\n";
			cout<<"反馈邮箱: mcsgameconnect@163.com\n";
			cout<<"如果你认为这个游戏好玩，请给我点个Star，Thanks!!!!!\n";
			cout<<"启动游戏代表你已同意上述条款\n";	
		}
		else cout<<"请输入正确数字\n";
		cout<<'\n';
		system("Pause");
	}
}