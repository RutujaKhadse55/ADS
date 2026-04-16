#include<iostream>
using namespace std;

int main(){
    int m,n;

    cout<<"Enter the number of attendees speaking spanish: "<<endl;
    cin>>m;
    int spanish[m];

    cout<<"Enter the spanish attendees: ";
    for(int i =0;i<m;i++){
        cin>>spanish[i];
    }

    cout<<"Enter the number of attendees speaking german: "<<endl;
    cin>>n;
    int german[n];

    cout<<"Enter the german atttendees: "<<endl;
    for(int i=0;i<n;i++){
        cin>>german[i];
    }

    cout<<"Union of spanish and german attendees: "<<endl;
    for(int i=0;i<m;i++){
        cout<<spanish[i]<<endl;
    }

    for(int i=0;i<n;i++){
        bool found = false;
        for(int j=0;j<n;j++){
            if(german[i]==spanish[j]){
                found = true;
                break;
            }
        }
        if(!found){
            cout<<german[i]<<endl;
        }
    }

    cout<<"Intersection of Spanish and German Attendees: "<<endl;

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(spanish[i]==german[j]){
                cout<<spanish[i]<<endl;
                break;
            }
        }
    }

    cout<<"Difference (Spanish-German)"<<endl;
    for(int i=0;i<m;i++){
        bool found = false;
        for(int j=0;j<n;j++){
            if(spanish[i]==german[j]){
                found = true;
                break;
            }
        }
        if(!found){
            cout<<spanish[i]<<endl;
        }
    }
    cout<<endl;
    return 0;
}