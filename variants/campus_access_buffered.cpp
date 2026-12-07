#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;
vector<string>answers;
class user
{
    public:
    bool status;
    string username;
    string role;
    user(string username, string role)
    {
        status=0;
        this->username=username;
        this->role=role;
    }

};
vector<user>all;
vector<user>inactive_users;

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
void inactives()
{
    inactive_users.clear();
    for (int i=0;i<all.size();i++)
    {
        if (all[i].status==0)
            inactive_users.push_back(all[i]);
    }
}
int Alpha_Sort()
{
    inactives();
    if (inactive_users.size()!=0)
    {
        for(int i=0;i<inactive_users.size()-1;i++)
        {
            for(int j=0;j<inactive_users.size()-1;j++)
            {
                if(compare(inactive_users[j].username,inactive_users[j+1].username)>0)
                {
                    string dummy=inactive_users[j].username;
                    inactive_users[j].username=inactive_users[j+1].username;
                    inactive_users[j+1].username=dummy;
                }
            }
        }
        return 0;
    }
    return 0;

}
int Register(string username, string role)
{
    for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username)
        {
            answers.push_back("INVALID USERNAME");
            return 0;
        }
    }
    if (role=="ADMIN" || role=="MENTOR" || role=="MEMBER")
    {
        answers.push_back("WAITING FOR ACCEPT");
        all.push_back(user(username,role));
        return 0;
    }
        answers.push_back("INVALID ROLE");
        return 0;
}
int Approve(string username1, string username2)
{
    for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username1)
        {
            if(all[i].status==1)
            {
                if (all[i].role=="ADMIN")
                {
                    for (int j=0;j<all.size();j++)
                    {
                        if (all[j].username==username2)
                        {
                            if (all[j].status==0)
                            {
                                all[j].status=1;
                                string dummy= all[j].username+" ACTIVATED";
                                answers.push_back(dummy);
                                return 0;
                            }
                            string dummy=all[j].username+" IS ACTIVE";
                            answers.push_back(dummy);
                            return 0;
                        }
                    }
                    answers.push_back("INVALID USERNAME");
                    return 0;
                }
                string dummy=all[i].username+" IS NOT ADMIN";
                answers.push_back(dummy);
                return 0;
            }
            answers.push_back("WAITING FOR ADMIN");
            return 0;
        }
    }
    answers.push_back("INVALID USERNAME");
    return 0;
}
int Reject(string username1, string username2)
{
   for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username1)
        {
            if(all[i].status==1)
            {
                if (all[i].role=="ADMIN")
                {
                    for (int j=0;j<all.size();j++)
                    {
                        if (all[j].username==username2)
                        {
                            if (all[j].status==1)
                            {
                                string dummy=all[j].username+" IS ACTIVE";
                                answers.push_back(dummy);
                                return 0;
                            }
                            string dummy=all[j].username+" REJECTED";
                            answers.push_back(dummy);
                            all.erase(all.begin()+j); //change if it got time limit.
                            return 0;
                        }
                    }
                    answers.push_back("INVALID USERNAME");
                    return 0;
                }
                string dummy=all[i].username+" IS NOT ADMIN";
                answers.push_back(dummy);
                return 0;
            }
            answers.push_back("WAITING FOR ADMIN");
            return 0;
        }
    }
    answers.push_back("INVALID USERNAME");
    return 0; 
}
int Queue(string username)
{
    for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username)
        {
            if (all[i].status==1)
            {
                if (all[i].role=="MEMBER")
                {
                    answers.push_back("NOT ENOUGH ACCESS");
                    return 0;
                }
                Alpha_Sort();
                if (inactive_users.size()==0)
                {
                    answers.push_back("NO USER");
                    return 0;
                }
                string dummy="";
                for (int j=0;j<inactive_users.size();j++)
                {
                    dummy=dummy+inactive_users[j].username+" ";
                }
                answers.push_back(dummy);
                return 0;
            }
            answers.push_back("WAITING FOR ADMIN");
            return 0;
        }
    }
    answers.push_back("INVALID USERNAME");
    return 0;
}
int ChangeRole(string username1, string username2, string role)
{
    for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username1)
        {
            for (int j=0;j<all.size();j++)
            {
                if (all[j].username==username2)
                {
                    if (all[i].status==1 && all[j].status==1)
                    {
                        if (role=="ADMIN" || role=="MENTOR" || role=="MEMBER")
                        {
                            if ((all[i].role=="ADMIN" && (all[j].role=="MEMBER" || all[j].role=="MENTOR")) 
                                || (all[i].role=="MENTOR" && all[j].role=="MEMBER"))
                                {
                                    if((all[i].role=="ADMIN") || (all[i].role=="MENTOR" && (role=="MENTOR" || role=="MEMBER"))
                                        || (all[i].role=="MEMBER" && role=="MEMBER"))
                                        {
                                            if (all[j].role!=role)
                                            {
                                                all[j].role=role;
                                                answers.push_back("ROLE CHANGED SUCCESSFULLY");
                                                return 0;
                                            }
                                            answers.push_back("ALREADY HAS THIS ROLE");
                                            return 0;
                                        }
                                        answers.push_back("INVALID CHANGEROLE");
                                        return 0;
                                }
                                answers.push_back("NOT ENOUGH ACCESS");
                                return 0;
                        }
                        answers.push_back("INVALID ROLE");
                        return 0;
                    }
                    answers.push_back("WAITING FOR ADMIN");
                    return 0;
                }
            }
            answers.push_back("INVALID USERNAME");
            return 0;
        }
    }
    answers.push_back("INVALID USERNAME");
    return 0;
}
int Status(string username)
{
    for (int i=0;i<all.size();i++)
    {
        if (all[i].username==username)
        {
            if (all[i].status==1)
            {
                string dummy="username: "+all[i].username+" role: "+all[i].role+" active";
                answers.push_back(dummy);
                return 0;
            }
            string dummy="username: "+all[i].username+" role: "+all[i].role+" not active";
            answers.push_back(dummy);
            return 0;
        }
    }
    answers.push_back("INVALID USERNAME");
    return 0;
}
int main()
{       
    all.push_back(user("ADMIN","ADMIN"));
    all[0].status=1;
    long int n;   
    string line;
    string command;
    string word1;
    string word2;
    string word3;
    int i=0;
    cin>>n;
    for (int counter=0;counter<=n;counter++)
    {  
        getline(cin, line);
        while (line[i]!='\0') 
        {
            if (line[i]!=' ') 
            {
                command.push_back(line[i]);
            }
            else if(command=="REGISTER")
            {
                    int j=i+1;
                        while (line[j]!=' ')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                        j++;
                        while (line[j]!='\0')
                        {
                            word2.push_back(line[j]);
                            j++;
                        }
                    Register(word1,word2);
                    word1.clear();
                    word2.clear();
                    break;
            }
            else if(command=="APPROVE")
            {
                    int j=i+1;
                        while (line[j]!=' ')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                        j++;
                        while (line[j]!='\0')
                        {
                            word2.push_back(line[j]);
                            j++;
                        }
                    Approve(word1,word2);
                    word1.clear();
                    word2.clear();
                    break;
            }
            else if(command=="REJECT")
            {
                    int j=i+1;
                        while (line[j]!=' ')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                        j++;
                        while (line[j]!='\0')
                        {
                            word2.push_back(line[j]);
                            j++;
                        }
                    Reject(word1,word2);
                    word1.clear();
                    word2.clear();
                    break;
            }
            else if(command=="QUEUE")
            {
                    int j=i+1;
                        while (line[j]!='\0')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                    Queue(word1);
                    word1.clear();
                    break;
            }
            else if(command=="CHANGEROLE")
            {
                    int j=i+1;
                        while (line[j]!=' ')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                        j++;
                        while (line[j]!=' ')
                        {
                            word2.push_back(line[j]);
                            j++;
                        }
                        j++;
                        while(line[j]!='\0')
                        {
                            word3.push_back(line[j]);
                            j++;
                        }
                    ChangeRole(word1,word2,word3);
                    word1.clear();
                    word2.clear();
                    word3.clear();
                    break;
            }
            else if(command=="STATUS")
            {
                    int j=i+1;
                        while (line[j]!='\0')
                        {
                            word1.push_back(line[j]);
                            j++;
                        }
                    Status(word1);
                    word1.clear();
                    break;

            }
            else
            {
                break;
            }
            i++;
        }
        line.clear();
        command.clear();
        i=0;
    }
    for (int counter=0;counter<answers.size();counter++)
    {
        cout<<answers[counter]<<endl;
    }
}