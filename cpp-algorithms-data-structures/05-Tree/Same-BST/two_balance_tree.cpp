#include"two_balance_tree.h"
template<typename T>
class treenode;
template<typename T>
treenode<T>* maketree(int n);
template<typename T>
treenode<T>* newnode(int V);
template<typename T>
treenode<T>* insert(treenode<T>* t, int V);
template<typename T>
int check(treenode<T>* t, int V);
template<typename T>
int judge(treenode<T>* t, int n);
template<typename T>
void resetT(treenode<T>* t);
template<typename T>
void freetree(treenode<T>* t);
template<typename T>
class treenode
{
	friend treenode<T>* maketree<T>(int n);
	friend treenode<T>* newnode<T>(int V);
	friend treenode<T>* insert<T>(treenode<T>* t, int V);
	friend int check<T>(treenode<T>* t, int V);
	friend int judge<T>(treenode<T>* t, int n);
	friend void resetT<T>(treenode<T>* t);
	friend void freetree<T>(treenode<T>* t);
	int v;
	treenode<T>* left;
	treenode<T>* right;
	int flag;
};
template<typename T>
treenode<T>* maketree(int n)
{
	treenode<T>* t;
	int V;
	cin >> V;
	t = newnode<T>(V);
	for (int i = 1;i < n;i++)
	{
		cin >> V;
		t = insert(t, V);
	}
	return t;
}
template<typename T>
treenode<T>* newnode(int V)
{
	treenode<T>* t = new treenode<T>;
	t->v = V;
	t->left = t->right = nullptr;
	t->flag = 0;
	return t;
}
template<typename T>
treenode<T>* insert(treenode<T>* t, int V)
{
	if (!t)t = newnode<T>(V);
	else
	{
		if (V > t->v)
			t->right = insert(t->right, V);
		else
			t->left = insert(t->left, V);
	}
	return t;
}
template<typename T>
int check(treenode<T>* t, int V)
{
	if (!t)return 0;
	if (t->flag)
	{
		if (V < t->v)return check(t->left, V);
		else if (V > t->v)return check(t->right, V);
		else return 0;
	}
	else
	{
		if (V == t->v)
		{
			t->flag = 1;
			return 1;
		}
		else return 0;
	}
}
template<typename T>
int judge(treenode<T>* t, int n)
{
	int  V, isequal = 0;
	cin >> V;
	if (V != t->v)isequal = 1;
	else t->flag = 1;
	for (int i = 1;i < n;i++)
	{
		cin >> V;
		if ((!isequal) && (!check(t, V)))isequal = 1;
	}
	if (isequal)return 0;
	else return 1;
}
template<typename T>
void resetT(treenode<T>* t)
{
	if (!t)return;
	if (t->left)resetT<T>(t->left);
	if (t->right)resetT<T>(t->right);
	t->flag = 0;
}
template<typename T>
void freetree(treenode<T>* t)
{
	if (!t)return;
	if (t->left)freetree<T>(t->left);
	if (t->right)freetree<T>(t->right);
	delete t;
}
int main()
{
	treenode<int>*t;
	int n,l;
	cin >> n;
	while (n)
	{
		cin >> l;
		t = maketree<int>(n);
		for (int i = 0;i < l;i++)
		{
			if (judge(t, n))
				cout << "yes" << endl;
			else
				cout << "no" << endl;
			resetT(t);
		}
		freetree(t);
		cin >> n;
	}
	return 0;
}
