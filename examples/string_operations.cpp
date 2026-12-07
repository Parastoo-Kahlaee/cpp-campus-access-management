#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;
int compare(string string1, string string2)
{
    int result=0;
    for (int i=0;i<min(string1.size(),string2.size());i++)
    {
        result=tolower(string1[i])-tolower(string2[i]);
        if (result!=0)
            return result;
    }
    if (min(string1.size(),string2.size())==max(string1.size(),string2.size()))
        return 0;
    else if (string1.size()<string2.size())
        return -1;
    else
        return 1;
}
int main()
{
    /*vector<string>vec;
    for (int i=0;i<10;i++)
    {
        string input;
        cin>>input;
        vec.push_back(input);
    }
    //sort(vec.begin(),vec.end());
    for(int i=0;i<vec.size()-1;i++)
    {
        for(int j=0;j<vec.size()-1;j++)
        {
            if(compare(vec[j],vec[j+1])>0)
            {
                string dummy=vec[j];
                vec[j]=vec[j+1];
                vec[j+1]=dummy;
            }
        }
    }
    for (int i=0;i<10;i++)
    {
        cout<<vec[i]<<endl;
    }*/
    string n;
    string m;
    cin>>m>>n;
    string k=m+n;
    cout<<k;

}
