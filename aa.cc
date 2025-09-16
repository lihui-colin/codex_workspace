
/*
下面给出一种可通过所有数据范围 (n,m ≤ 6e5) 的做法与 C++ 实现。

思路（超简）

“好串”的判定可刻画为正则语言
1 (10)* 1*
——必须以 1 开始；每出现一个 0，后面必须跟一个 1；最后以 1 结束。
在子序列意义下，要求区间内最长能匹配这个正则的长度。

把这个正则编成一个极小 DFA（3 个状态）并在“子序列”语义下做 DP 合并即可：

状态 0：尚未开始（还没取到第一 个 1）

状态 1：当前合法且以 1 结束（可继续取若干 1，或取一个 0 进入等待配对）

状态 2：刚取了 0，必须取一个后继 1 才能回到合法

字符对状态的可选“转移”（取该字符时贡献长度 +1；也可跳过该字符、留在原状态、贡献 0）：

字符 1：0→1、1→1、2→1

字符 0：1→2

其余转移均不可

将每个字符抽象成一个 3×3 的“转移矩阵”（半环为 max +：乘法=加法、加法=max，另有对角线 0 表示可跳过），
区间对应的矩阵就是这些矩阵的“乘积”。查询答案就是区间矩阵的 dp[0][1]（从起始到可接受状态的最大长度；若无解取 0）。
点翻转只需把一个叶子矩阵换成另一种，然后在线段树里向上重算即可，单次 O(log n)。

说明

线段树的节点存储该区间对应的 3×3 矩阵；合并为 max-plus 矩阵乘。

区间答案就是 matrix[0][1]；若为负无穷则输出 0。

单点翻转把叶子字符换成相反的 0/1 并自底向上重算。
*/

#include <bits/stdc++.h>
using namespace std;

struct Mat {
    // 3x3 max-plus matrix
    int a[3][3];
    Mat(int v = INT_MIN/4) { // -inf
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) a[i][j]=v;
    }
    static Mat forChar(char c){
        const int NINF = INT_MIN/4;
        Mat M(NINF);
        // skip: stay at same state with +0
        for (int i=0;i<3;i++) M.a[i][i]=0;
        if(c=='1'){
            // take '1': 0->1, 1->1, 2->1
            M.a[0][1] = max(M.a[0][1], 1);
            M.a[1][1] = max(M.a[1][1], 1);
            M.a[2][1] = max(M.a[2][1], 1);
        }else{ // '0'
            // take '0': 1->2
            M.a[1][2] = max(M.a[1][2], 1);
        }
        return M;
    }
};

Mat operator*(const Mat& A, const Mat& B){
    const int NINF = INT_MIN/4;
    Mat C(NINF);
    for(int i=0;i<3;i++){
        for(int k=0;k<3;k++){
            int best = NINF;
            for(int j=0;j<3;j++){
                if(A.a[i][j]==NINF || B.a[j][k]==NINF) continue;
                best = max(best, A.a[i][j] + B.a[j][k]);
            }
            C.a[i][k]=best;
        }
    }
    return C;
}

struct SegTree{
    int n;
    string s;
    vector<Mat> seg;
    SegTree(const string& str): n((int)str.size()), s(" "+str){ // 1-indexed
        seg.assign(4*n+4, Mat());
        build(1,1,n);
    }
    void build(int p,int l,int r){
        if(l==r){ seg[p]=Mat::forChar(s[l]); return; }
        int m=(l+r)>>1;
        build(p<<1,l,m); build(p<<1|1,m+1,r);
        seg[p]=seg[p<<1]*seg[p<<1|1];
    }
    void update(int idx){
        update(1,1,n,idx);
    }
    void update(int p,int l,int r,int idx){
        if(l==r){ 
            s[idx] = (s[idx]=='0' ? '1' : '0');
            seg[p]=Mat::forChar(s[idx]);
            return;
        }
        int m=(l+r)>>1;
        if(idx<=m) update(p<<1,l,m,idx);
        else update(p<<1|1,m+1,r,idx);
        seg[p]=seg[p<<1]*seg[p<<1|1];
    }
    Mat query(int L,int R){ return query(1,1,n,L,R); }
    Mat query(int p,int l,int r,int L,int R){
        if(L<=l && r<=R) return seg[p];
        int m=(l+r)>>1;
        if(R<=m) return query(p<<1,l,m,L,R);
        if(L>m)  return query(p<<1|1,m+1,r,L,R);
        return query(p<<1,l,m,L,R) * query(p<<1|1,m+1,r,L,R);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    if(!(cin>>n>>m)) return 0;
    string s; cin>>s;
    SegTree st(s);
    for(int i=0;i<m;i++){
        int tp; cin>>tp;
        if(tp==1){
            int l,r; cin>>l>>r;
            Mat M = st.query(l,r);
            int ans = M.a[0][1];
            if(ans < 0) ans = 0; // 无法取到合法子序列时
            cout<<ans<<"\n";
        }else{ // tp==2，单点翻转：把 0/1 互换
            int x; cin>>x;
            st.update(x);
        }
    }
    return 0;
}
