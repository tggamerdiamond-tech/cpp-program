#include<bits/stdc++.h>
using namespace std;
void input( vector<vector<int>>& arr, int r, int c)
{
    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            cout<<"enter the number";
            cin>>arr[i][j];
        }
    }

}
void output(const vector<vector<int>>& arr, int r, int c)
{
    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            cout<<arr[i][j]<<" ";
        }
        cout<<endl;
    }
}
void cal( const vector<vector<int>>& a, const vector<vector<int>>& b)
{
    if (a.empty() || b.empty() || a[0].size() != b.size())
    {
        cout << "Matrix multiplication not possible: columns of A must equal rows of B." << endl;
        return;
    }
    int o = a.size();
    int y=b[0].size();
    vector<vector<int>> ans(o,vector<int>(y,0));
    for(int i=0;i<o;i++)
    {
        for(int j=0;j<y;j++)
        {
            for(int k=0; k<a[0].size();k++)
            {
                ans[i][j]+=a[i][k]*b[k][j];
            }
        }
    }
    output(ans,o,y);
}
int main()
{
    int n,m;
    cout<<"enter the row range"<<endl;
    cin>>n;
    cout<<"enter the coloumn range "<<endl;
    cin>>m;
    vector<vector<int>> a(n,vector<int>(m,0));
    input( a,n,m);
    output(a,n,m);
    int p,q;
    cout<<"enter the row range"<<endl;
    cin>>p;
    cout<<"enter the coloumn range "<<endl;
    cin>>q;
    vector<vector<int>> b(p,vector<int>(q,0));
    input(b,p,q);
    output(b,p,q);
    cal(a,b);
    return 0;

}
