#include<iostream>
#include<vector>
using namespace std;
class Lift{
    string id;
    int currentFloor;
    int minFloor,maxFloor;
    int capacity,usedCapacity;
    bool underMaintanenece;
    string direction;
    
    public:
    Lift(string id,int minFl,int maxFl,int cap ){
        this->id=id;
        currentFloor=0;
        minFloor=minFl;
        maxFloor=maxFl;
        capacity=cap;
        usedCapacity=0;
        underMaintanenece=false;
        direction="IDLE";
    }
    int  getFloor(){
        return currentFloor;
    }
    string getID(){
        return id;
    } 
    bool isAvailable(int src,int dest){
        return !underMaintanenece && src>=minFloor && src<=maxFloor && dest>=minFloor && dest<=maxFloor;
    }

    bool canTakePassengers(int count){
         return (usedCapacity+count)<=capacity;
    }
    void addPassengers(int count){
        usedCapacity+=count;
    }
    void showStatus(){
        cout<<id<<" at floor "<<currentFloor
        <<" Capacity"<<"[ "<<usedCapacity<<" / "<< capacity<<" ]";
    }
    void moveTo(int dest){
        currentFloor=dest;
    }

};
class LiftSystem{
    vector<Lift>lifts;
    public:
     LiftSystem(){
        lifts.push_back(Lift("L1",0,5,6));
        lifts.push_back(Lift("L2",0,5,6));
        lifts.push_back(Lift("L3",6,10,8));
        lifts.push_back(Lift("L4",6,10,8));
        lifts.push_back(Lift("L5",0,10,10));
     }

     void showAllPositions(){
        for(auto& l:lifts){
            cout<<l.getID() << " at floor " << l.getFloor()<<"\n";
           
        }
     }
     void assignLift(int src,int dest,int passengers){
        Lift* chosen=nullptr;
        int bestDist=INT_MAX;
        for(auto& l:lifts){
            if(!l.isAvailable(src,dest)) continue;
            if(!l.canTakePassengers(passengers)) continue;
            int dist=abs(l.getFloor()-src);
            if(dist<bestDist){
                bestDist=dist;
                chosen=&l;
            }
        }
        if(chosen){
            cout<<"------------\n";
            cout<<chosen->getID() <<" is assigned\n";
            cout<<"------------\n";
            chosen->moveTo(dest);
            chosen->addPassengers(passengers);
            chosen->showStatus();
        }
        else{
            cout<<"No lift available\n";
        }
     }
};
int main(){
   LiftSystem ls;
   int choice;
   do{
         cout<<"\n1.Show All Lifts 2.Request Lift 3.Exit\n";
         cout<<"Enter choice: ";
         cin>>choice;

         switch(choice){
            case 1:
               ls.showAllPositions();
               break;
            case 2:{
                int src,dest,passengers;
                cout<<"Enter source: ";
                cin>>src;
                cout<<"Enter destination: ";
                cin>>dest;
                cout<<"Enter no of passengers: ";
                cin>>passengers;
                ls.assignLift(src,dest,passengers);
                break;
            }
            case 3:
               cout<<"Exiting\n";
               break;
            default:
                cout<<"Invalid Choice\n";   
         }
   }while(choice!=3);
   return 0;
}