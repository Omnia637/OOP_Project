// ConsoleApplication3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include<vector>
#include<string>
#include <memory>
#include <functional>
#include <iostream>
using namespace std;
class INotificationChannel {
public:
    virtual void Send(const string& message, const string& recipient) = 0;
    virtual ~INotificationChannel() {}
};
class EmailNotification : public INotificationChannel {
public:
    void Send(const string& message, const string& recipient) override {
        cout << "Email sent to " << recipient << ": " << message << endl;
    }
};

class SMSNotification : public INotificationChannel {
public:
    void Send(const string& message, const string& recipient) override {
        cout << "SMS sent to " << recipient << ": " << message << endl;
    }
};

class PushNotification : public INotificationChannel {
public:
    void Send(const string& message, const string& recipient) override {
        cout << "Push notification sent to " << recipient << ": " << message << endl;
    }
};
class NotificationFactory {
public:
    static unique_ptr<INotificationChannel> GetChannel(const string& channelType) {
        if (channelType == "email")
            return make_unique<EmailNotification>();
        else if (channelType == "sms")
            return make_unique<SMSNotification>();
        else if (channelType == "push")
            return make_unique<PushNotification>();
        else
            throw invalid_argument("Invalid channel type");
    }
};
class User {
public:
    string name;
    string email;
    string phone;
    vector<string> enabledChannels;
};
class NotificationManager {
private:
    vector<User> users;
public:
    void AddUser(const User& user) {
        users.push_back(user);
    }

    void NotifyAll(const string& message) {
        for (const auto& user : users) {
            for (const auto& channelType : user.enabledChannels) {
                auto channel = NotificationFactory::GetChannel(channelType);
                string recipient;
                if (channelType == "email") recipient = user.email;
                else if (channelType == "sms") recipient = user.phone;
                else recipient = user.name; 
                channel->Send(message, recipient);
            }
        }
    }
};
class EventPublisher {
private:
    vector<function<void(string)>> observers;
public:
    void Subscribe(function<void(string)> observer) {
        observers.push_back(observer);
    }

    void TriggerEvent(const string& message) {
        for (auto& observer : observers)
            observer(message);
    }
};

int main()
{
        NotificationManager notificationManager;
        EventPublisher eventPublisher;

        User user1;
        user1.name = "Omnia";
        user1.email = "omnia@mail.com";
        user1.phone = "01000000000";
        user1.enabledChannels = { "email", "sms" };

        User user2;
        user2.name = "Ahmed";
        user2.email = "ahmed@mail.com";
        user2.phone = "01111111111";
        user2.enabledChannels = { "push" };

        notificationManager.AddUser(user1);
        notificationManager.AddUser(user2);

        eventPublisher.Subscribe([&](string msg) { notificationManager.NotifyAll(msg); });
        eventPublisher.TriggerEvent("Welcome to the Notification System!");
    return 0;
}


    