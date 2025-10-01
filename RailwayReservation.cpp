#include<iostream>
#include <vector>
using namespace std;
class Train{
    int trainNo;
    string trainName,source,destination;
    int seats;

    public:
      Train(int trNo,string trName,string src,string dest,int seat){
        trainNo=trNo;
        trainName=trName;
        source=src;
        destination=dest;
        seats=seat;
      }
      void showTrainInfo(){
        cout <<" Train :"<<trainNo<<"-"<<trainName
        <<"("<<source<<"-->"<<destination<<")"
        <<" Seats Available: "<<seats<<"\n";
      }
      int getTrainNo(){
        return trainNo;
      }
      bool bookSeat(){
        if(seats>0){
            seats--;
            return true;
        }
        return false;
      }
      void cancelSeat(){
        seats++;
      }
};

class Passenger{
   string name;
   int age;
   public:
    Passenger(string n,int a){
        name=n;
        age=a;
    }
    void showPassengers(){
        cout<<"Passenger: "<<name<<", Age: "<<age;
    }

};
class Ticket{
 int ticketID;
 static int counter;
 Passenger passenger;
 Train train;
 public:
  Ticket(Passenger p,Train t):passenger(p), train(t){
    ticketID=++counter;
  };
  void showTicket(){
      cout<<"\n---Ticket "<<ticketID<<"----\n";
      passenger.showPassengers();
      train.showTrainInfo();
  }

  int getTicketID(){
    return ticketID;
  }
  Train& getTrain(){
    return train;
  }
};
class Reservation{
vector<Train>trains;
vector<Ticket>tickets;
 public:
  void addTrains(Train t){
    trains.push_back(t);
  }
  void showAllTrains(){
    for(auto & t:trains){
        t.showTrainInfo();
    }
  }
  void bookTicket(Passenger p,int trainNo){
    for(auto & t:trains){
        if(trainNo==t.getTrainNo()){
            if(t.bookSeat()){
                Ticket ticket(p,t);
                tickets.push_back(ticket);
                ticket.showTicket();
            }
             
            else{
                cout<<"No seats available\n";
             }
            break;
        }
    }
   }

   void cancellation(int ticketID){
    for(int i=0;i<tickets.size();i++){
        if(tickets[i].getTicketID()==ticketID){
                 cout<<"Ticket "<<ticketID <<"is cancelled\n";
                 tickets[i].getTrain().cancelSeat();
                 tickets.erase(tickets.begin()+i);
                 return;
        }
    }
    cout<<"Ticket not found\n";
   }
};
 int Ticket::counter=0;
int main(){
  Reservation rs;
  rs.addTrains(Train(101,"Express23","chennai","madurai",2));
  rs.addTrains(Train(102,"Express21","chennai","trichy",3));
  rs.addTrains(Train(103,"Express22","kerala","chennai",4));
  rs.addTrains(Train(104,"Express22","erode","chennai",1));

  int choice;
  do{
     cout<<"\n 1.Show Trains\n2.Book Ticket\n3.Cancel Ticket\n4.Exit\n Enter choice: ";
     cin>>choice;
     switch(choice){
        case 1:
            rs.showAllTrains();
            break;
        case 2:{
            string name;
            int age,trainNo;
            cout<<"Enter name and age: ";
            cin>>name>>age;
            cout<<"Enter train number: ";
            cin>>trainNo;
            Passenger p(name,age);
            rs.bookTicket(p,trainNo);
            break;
            }
        case 3:{
            int ticketID;
            cout<<"Enter ticket id to cancel: ";
            cin>>ticketID;
            rs.cancellation(ticketID);
            break;
            }
        case 4:
            cout<<"Exiting\n";
            break;
        default:
            cout<<"Invalid choice";
     }
  }while(choice!=4);
  
}