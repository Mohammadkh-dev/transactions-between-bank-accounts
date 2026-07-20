#include<pthread.h>
#include<stdio.h>
#include<unistd.h>
#include <stdlib.h>
#include <time.h>

struct Account
{
    int id;
    int balance;
    pthread_mutex_t Mu;
};

struct Transaction
{
    struct  Account* Payer;
    struct  Account* Receiver;
    int value;
    int threadId;
};

void *fun1(void *arg);


int main()
{
 
  int t , Ac = 0 ;
  int Ar1 = 0;
  int Ar2 = 0;
  srand(time(NULL));
  while(Ac < 2)
  {
    printf("Enter a number Accounts: ");
    scanf("%d", &Ac);
    if(Ac < 2)
    {
      printf("At least 2 accounts are required.\n") ;
    }
  }
  struct  Account Accounts[Ac];
  for(int j = 0 ; j < Ac ; j++)
  {
    pthread_mutex_init(&Accounts[j].Mu,NULL);
    Accounts[j].id = j;
    Accounts[j].balance = rand() % 901 + 100;
    printf("Account %d balance = %d\n", j, Accounts[j].balance);

  }
 
  printf("Enter a number threads: ");
  scanf("%d", &t);
  pthread_t threads[t];
  struct Transaction Tr[t];
  for(int i = 0 ; i < t ; i++)
  {
    Ar1 = rand() % Ac;
    Ar2 = rand() % Ac;
    
    while(Ar1 == Ar2)
    {
      Ar2 = rand() % Ac;
    }
    Tr[i].Payer    = &Accounts[Ar1];
    Tr[i].Receiver = &Accounts[Ar2];
    Tr[i].value   = rand() % 20 + 1;
    Tr[i].threadId = i;
    printf("Transaction %d : from Account %d to Account %d value %d\n" , i , Ar1 , Ar2 , Tr[i].value);
    pthread_create( &threads[i] , NULL ,fun1, &Tr[i]);
  }
  printf("\n");

  for(int i = 0 ; i < t ; i++)
  {
    pthread_join(threads[i],NULL);
  }

  printf("\nTransaction results:\n ");

  for(int k = 0 ; k < Ac ; k++)
  {
   
    printf("Account %d balance = %d\n", k, Accounts[k].balance);

  }

  return 0;
}


void *fun1( void *arg)
{
    sleep(1);
    struct Transaction *Tr = (struct Transaction*)arg;
    struct Account* First;
    struct Account* second;
 

   if (Tr-> Payer->id  < Tr-> Receiver ->id)
   {
       First  = Tr->Payer;
       second = Tr->Receiver;
   }
   else  
   {
       First    = Tr->Receiver;
       second   = Tr->Payer;
   }
   printf("Thread %d trying to acquire lock Account %d\n", Tr->threadId ,First->id );
   pthread_mutex_lock(&First->Mu);
   printf("Thread  %d  acquired first_mutex(Account %d)\n",Tr->threadId ,First->id );

   sleep(1);
  
   printf("Thread %d trying to acquire lock Account %d (second) \n", Tr->threadId ,second->id);
   pthread_mutex_lock(&second->Mu);
   printf("Thread  %d  acquired second_mutex(Account %d)\n",Tr->threadId , second->id);

   

  if (Tr->Payer->balance >= Tr->value)
  {
      Tr->Payer->balance       -=Tr-> value;
      Tr->Receiver->balance    +=Tr-> value;
     
  }
  else
  {
    printf("Not enough balance!!!!!!!!!!!!!!! ");

  }
 
  printf("Thread %d released first_mutex(lock Account %d)\n",Tr->threadId,First->id);
  pthread_mutex_unlock(&First->Mu);
  printf("Thread %d released second_mutex(lock Account %d)\n",Tr->threadId,second->id);
  pthread_mutex_unlock(&second->Mu);
  

  return NULL;	
}










