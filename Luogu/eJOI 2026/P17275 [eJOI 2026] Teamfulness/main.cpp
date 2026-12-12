#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N_=1e6+5; 
vector<int>e[N_],A;
int dis_1[N_],dis_2[N_],up[N_],d[N_],col[N_];
long long sum[N_],col_sum[N_],col_all[N_];
set<int>st;
void dfs(int u,int fa){
	dis_1[u]=dis_2[u]=0;
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		dfs(v,u);
		if(dis_1[u]<dis_1[v]+1){
			dis_2[u]=dis_1[u];
			dis_1[u]=dis_1[v]+1;
		}
		else if(dis_2[u]<dis_1[v]+1)
			dis_2[u]=dis_1[v]+1;
	}
}
void DFS(int u,int fa){
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		if(dis_1[u]==dis_1[v]+1)up[v]=max(up[u],dis_2[u])+1;
		else up[v]=max(up[u],dis_1[u])+1;
		DFS(v,u);
	}
}
void dfs_(int u,int fa){
	sum[u]=0;
	col[A[u]]++;
	int son_sum=0;
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa||dis_1[v]+1!=dis_1[u])continue;
		son_sum++;
		dfs_(v,u);
		sum[u]+=sum[v];
	}
	if(!son_sum)sum[u]=1;
	col[A[u]]--;
	if(!col[A[u]]){
		col_sum[A[u]]+=sum[u];
		st.insert(A[u]);
	}
} 
long long teamfulness(int N,int K,std::vector<int>a,std::vector<int>u,std::vector<int>v){
	for(int i=0;i<N-1;i++){
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
	A=std::move(a);
	A.resize(N+5);
	dfs(0,-1);
	up[0]=0;
	DFS(0,-1);
	int mx=0;
	for(int i=0;i<N;i++)mx=max(mx,dis_1[i]+max(up[i],dis_2[i]));
	int root=0;
	if(mx%2==0){
		int id=-1;
		for(int i=0;i<N;i++)
			if(dis_1[i]+max(up[i],dis_2[i])==mx&&dis_1[i]==max(up[i],dis_2[i])){
				id=i;
				break;
			}
		root=id;
	}
	else{
		int id_1=-1,id_2=-1;
		for(int i=0;i<N;i++)
			if(dis_1[i]+max(up[i],dis_2[i])==mx&&abs(dis_1[i]-max(up[i],dis_2[i]))==1){
				if(id_1==-1)id_1=i;
				else{
					id_2=i;
					break;
				}
			}
		for(int i=0;i<(int)e[id_1].size();i++){
			int v_=e[id_1][i];
			if(v_==id_2){
				e[id_1].erase(e[id_1].begin()+i);
				break;
			}
		}
		for(int i=0;i<(int)e[id_2].size();i++){
			int v_=e[id_2][i];
			if(v_==id_1){
				e[id_2].erase(e[id_2].begin()+i);
				break;
			}
		}
		e[N].push_back(id_1);
		e[id_1].push_back(N);
		e[N].push_back(id_2);
		e[id_2].push_back(N);
		root=N;
		A[N]=K;
	}
	for(int i=0;i<=N;i++)dis_1[i]=dis_2[i]=0;
	dfs(root,-1);
	long long all=0;
	st.clear();
	for(int i=0;i<(int)e[root].size();i++){
		int u_=e[root][i];
		if (dis_1[u_]+1!=dis_1[root])continue;
		dfs_(u_,root);
		for(auto c:st)col_sum[c]=0;
		all+=sum[u_];
		st.clear();
	}
	long long ans=0,ans_=0;
	for(int i=0;i<(int)e[root].size();i++){
		int u_=e[root][i];
		if (dis_1[u_]+1!=dis_1[root])continue;
		dfs_(u_,root);
		for(auto c:st){
			if(root<N&&c==A[root])continue;
			ans+=(all-sum[u_])*col_sum[c]-col_all[c]*col_sum[c];
			col_all[c]+=col_sum[c];
		}
		if(root<N)ans_+=sum[u_]*(all-sum[u_]);
		for(auto c:st)col_sum[c]=0;
		st.clear();
	}
	return ans+ans_/2;
}