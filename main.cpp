#include<bits/stdc++.h>
using  namespace std;
struct book
{   int bid;
    char bt[50];
    int oid=0;
};
struct histrecord
{
    int bid;
    int fr;
    int to;
};
void ADDTOLIB()
 {  book cur ;
    cout<<" GIVE THE BOOK ID"<<endl;
    cin>>cur.bid; 
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<"GIVE THE BOOK TITLE"<<endl;
    cin.getline(cur.bt,50); cur.oid=0;
    book mov;
    int k=0;
    ifstream checker("datalib.dat",ios::binary);
    while(checker.read((char*)&mov,sizeof(mov)))
    {
            if(mov.bid==cur.bid){k=1;
             break;}

    }
    checker.close();

    
    if(k==0)
    {
    ofstream editor("datalib.dat",ios::binary|ios::app);
    editor.write((char *)&cur,sizeof(cur));
     editor.close();
     cout<<"THE BOOK IS ADDED SUCCESSFULLY"<<endl;
    }
    else
    {
        cout<<"A BOOK WITH THE SAME INDEX ALREADY EXISTS "<<" THE BOOK GIVEN CANNOT BE ADDED"<<endl;
    }
    
 return ;}
 void DELFROMLIB()
  {
    book cur ;
    cout<<" GIVE THE BOOK ID"<<endl;
   int bid; cin>>bid;
    ifstream reader("datalib.dat",ios::binary);
    ofstream editor("temp.dat",ios::binary|ios::app);
    int k=2;
    while(reader.read((char *)&cur,sizeof(cur)))
    {
        if(cur.bid!=bid)
        {
            editor.write((char*)&cur,sizeof(cur));

        }
        else
        {
            if(cur.oid==0)
            {
             k=0;
            }
            else
            {    editor.write((char*)&cur,sizeof(cur));
                k=1;
            }
        }    
    }
     if(k==1)cout<<"CANT DELETE BOOK IT IS CURRENTLY ISSUED TO A STUDENT";
    else if(k==0) cout<<"BOOK DELETED SUCCESSFULLY";
     else cout<<"BOOK WAS NEVER ADDED TO LIBRARY";
     cout<<endl;
        reader.close(),editor.close();
        remove("datalib.dat");
        rename("temp.dat","datalib.dat");
 return ;}
void TAKEBACK()
{
    book cur ;
    cout<<" GIVE THE BOOK ID"<<endl;
     int bid; cin>>bid;
    ifstream reader("datalib.dat",ios::binary);
    ofstream editor("temp.dat",ios::binary|ios::app);
    int k=0;
    while(reader.read((char *)&cur,sizeof(cur)))
    {
        if(cur.bid!=bid)
        {
            editor.write((char*)&cur,sizeof(cur));

        }
        else
        {
            if(cur.oid==0)
            {    k=2;
                editor.write((char*)&cur,sizeof(cur));
            }
            else
            {   ofstream histadd("history.dat",ios::binary|ios::app);
                histrecord pres;pres.bid= bid;pres.fr=cur.oid;pres.to=0;
                histadd.write((char *)&pres,sizeof(pres));
                 histadd.close();
                k=1; cur.oid=0;
                editor.write((char*)&cur,sizeof(cur));
            }
        }    
    }
reader.close(),editor.close();
        remove("datalib.dat");
        rename("temp.dat","datalib.dat");
    if(k==2)cout<<"BOOK WAS INITIALLY WITH THE LIBRARY";
    else if(k==1)cout<<"BOOK TAKEN BACK SUCCESSFULLY";
     else cout<<"CANT ISSUE BOOK IT WAS NEVER  ADDED TO THE LIBRARY";
     std::cout<<endl;
return ;}
void ISSUEBOOK()
{   book cur ;
    cout<<" GIVE THE BOOK ID"<<endl;
     int bid; cin>>bid;
     cout<<" GIVE STUDENT ID"<<endl;
     int sid; cin>>sid;
    ifstream reader("datalib.dat",ios::binary);
    ofstream editor("temp.dat",ios::binary|ios::app);
    int k=2;
    while(reader.read((char *)&cur,sizeof(cur)))
    {
        if(cur.bid!=bid)
        {
            editor.write((char*)&cur,sizeof(cur));

        }
        else
        {
            if(cur.oid==0)
            {   ofstream histadd("history.dat",ios::binary|ios::app);
                histrecord pres;pres.bid= bid;pres.fr=cur.oid;pres.to=sid;
                histadd.write((char *)&pres,sizeof(pres));
                 histadd.close();
               cur.oid=sid;
                editor.write((char*)&cur,sizeof(cur));
                k=0;
            }
            else
            {   
                k=1; editor.write((char*)&cur,sizeof(cur));
            }
        }    
    }
    reader.close(),editor.close();
        remove("datalib.dat");
        rename("temp.dat","datalib.dat");
    if(k==2)cout<<"THIS BOOK WAS NEVER ADDED TO LIBRARY";
    else if(k==1)cout<<"CANT ISSUE BOOK IT IS CURRENTLY ISSUED TO ANOTHER STUDENT";
    else cout<<"BOOK ISSUED SUCCESSFULLY";
    std::cout<<endl;


return ;}
void viewlib()
{    book cur;
    ifstream reader("datalib.dat",ios::binary);
    cout<<" THE FOLLOWING BOOKS ARE AVAILABLE TO ISSUE"<<endl;;
     while(reader.read((char*)&cur,sizeof(cur)))
     {
        if(cur.oid==0)
        {
            std::cout<<cur.bid<<" "<<cur.bt<<endl;
        }

     }
     reader.close();
    return;
}
void viewout()
{  book cur;
    ifstream reader("datalib.dat",ios::binary);
     cout<<" THE FOLLOWING BOOKS ARE CURRENTLY ISSUED TO OTHER STUDENTS"<<endl;
     while(reader.read((char*)&cur,sizeof(cur)))
     {
        if(cur.oid!=0)
        {
            std::cout<<cur.bid<<" "<<cur.bt<<endl;
        }

     }
     reader.close();
    return ;
}
void viewhist()
{ histrecord cur;
    ifstream viewer("history.dat",ios::binary);
   
    while(viewer.read((char*)&cur,sizeof(cur)))
    {
        std::cout<<"IND: "<<" "<<cur.bid<<"  FROM: "<<cur.fr<<" TO: "<<cur.to<<endl;
    }
    viewer.close();
    return ;
}
int main()
  {
    while(1)
    {    cout<<"------"<<"NEW OPERATION"<<"------"<<endl;
         cout<<"1->ADD A BOOK TO LIBRARY"<<endl;
        cout<<"2->REMOVE A BOOK FROM LIBRARY"<<endl;
        cout<<"3->ISSUE A BOOK TO A STUDENT "<<endl;
        cout<<"4-> TAKEBACK A BOOK FROM A STUDENT"<<endl;
        cout<<"5-> BOOKS THAT ARE AVAILABLE NOW"<<endl;
        cout<<"6->BOOKS IN LIBRARY BUT NOT AVAILABLE RIGHT NOW"<<endl;
        cout<<"7->VIEW ALL THE TRANSACTIONS BETWEEN STUDENTs AND LIBRARY"<<endl;
        cout<<"8-> EXIT"<<endl;
        int op; cin>>op;
        if(op==1)ADDTOLIB();
        else if(op==2)DELFROMLIB();
        else if(op==3)ISSUEBOOK();
        else if(op==4) TAKEBACK();
        else if(op==5)viewlib();
        else if(op==6)viewout();
        else if(op==7)viewhist();
        else break;
    }
    return  0;
  }
