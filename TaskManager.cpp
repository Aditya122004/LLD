#include<bits/stdc++.h>
using namespace std;
enum class Priority {
    LOW,
    MEDIUM,
    HIGH
};
enum class Status {
    PENDING,
    IN_PROGRESS,
    COMPLETED
};

class Task {
private:
    int taskId;
    int userId;
    string title;
    string description;
    string dueDate;
    Priority priority;
    Status status;

public:
    Task(int taskId,
         int userId,
         string title,
         string description,
         string dueDate,
         Priority priority,
         Status status)
    {
        this->taskId = taskId;
        this->userId = userId;
        this->title = title;
        this->description = description;
        this->dueDate = dueDate;
        this->priority = priority;
        this->status = status;
    }

    int getTaskId() const {
        return taskId;
    }

    int getUserId() const {
        return userId;
    }

    Priority getPriority() const {
        return priority;
    }

    Status getStatus() const {
        return status;
    }

    string getTitle() const {
        return title;
    }

    string getDescription() const {
        return description;
    }

    string getDueDate() const {
        return dueDate;
    }

    void updateTask(string newTitle, string newDescription) {
        title = newTitle;
        description = newDescription;
    }

    void updatePriority(Priority p) {
        priority = p;
    }

    void updateStatus(Status s) {
        status = s;
    }

    void display() const {
        cout << "Task ID : " << taskId << endl;
        cout << "Title   : " << title << endl;
        cout << "Desc    : " << description << endl;
        cout << "DueDate : " << dueDate << endl;
        cout << "User ID : " << userId << endl;

        cout << "Priority: ";
        if(priority == Priority::LOW) cout << "LOW";
        else if(priority == Priority::MEDIUM) cout << "MEDIUM";
        else cout << "HIGH";

        cout << endl;

        cout << "Status  : ";
        if(status == Status::PENDING) cout << "PENDING";
        else if(status == Status::IN_PROGRESS) cout << "IN_PROGRESS";
        else cout << "COMPLETED";

        cout << endl;
        cout << "--------------------------" << endl;
    }
};

class User {
private:
    int userId;
    string name;

public:
    User(int id, string name) {
        userId = id;
        this->name = name;
    }

    int getUserId() const {
        return userId;
    }

    string getName() const {
        return name;
    }
};

class TaskManager {

private:
    unordered_map<int, User*> users;
    unordered_map<int, Task*> tasks;
    unordered_map<int, vector<int>> userTasks;
public:

    void addUser(User* user) {
        users[user->getUserId()] = user;
    }

    void addTask(Task* task) {

        if(users.count(task->getUserId()) == 0) {
            cout << "User doesn't exist.\n";
            return;
        }

        tasks[task->getTaskId()] = task;
        userTasks[task->getUserId()].push_back(task->getTaskId());
    }

    Task* getTask(int taskId) {

        if(tasks.count(taskId) == 0)
            return nullptr;

        return tasks[taskId];
    }
    void updateTask(int taskId,
                    string title,
                    string description) {

        Task* task = getTask(taskId);

        if(task)
            task->updateTask(title, description);
    }
    void changePriority(int taskId,
                        Priority priority) {
        Task* task = getTask(taskId);
        if(task)
            task->updatePriority(priority);
    }
    void changeStatus(int taskId,
                      Status status) {
        Task* task = getTask(taskId);
        if(task)
            task->updateStatus(status);
    }
    void deleteTask(int taskId) {
        if(tasks.count(taskId) == 0)
            return;
        int userId = tasks[taskId]->getUserId();
        auto &v = userTasks[userId];
        v.erase(remove(v.begin(), v.end(), taskId), v.end());
        delete tasks[taskId];
        tasks.erase(taskId);
    }
    vector<Task*> getTasksByUser(int userId) {
        vector<Task*> ans;
        if(userTasks.count(userId) == 0)
            return ans;

        for(int taskId : userTasks[userId])
            ans.push_back(tasks[taskId]);

        return ans;
    }

    vector<Task*> getTasksByPriority(Priority priority) {

        vector<Task*> ans;

        for(auto &entry : tasks) {

            if(entry.second->getPriority() == priority)
                ans.push_back(entry.second);
        }

        return ans;
    }

    vector<Task*> getTasksByStatus(Status status) {

        vector<Task*> ans;

        for(auto &entry : tasks) {

            if(entry.second->getStatus() == status)
                ans.push_back(entry.second);
        }

        return ans;
    }

    void displayTasks(vector<Task*> taskList) {

        if(taskList.empty()) {
            cout << "No Tasks Found\n";
            return;
        }

        for(Task* task : taskList)
            task->display();
    }

    ~TaskManager() {

        for(auto &entry : tasks)
            delete entry.second;

        for(auto &entry : users)
            delete entry.second;
    }
};

int main() {
    TaskManager manager;
    User* u1 = new User(1, "Aditya");
    User* u2 = new User(2, "Rahul");
    manager.addUser(u1);
    manager.addUser(u2);
    Task* t1 = new Task(
        101,
        1,
        "Complete LLD",
        "Finish Task Manager design",
        "05-08-2026",
        Priority::HIGH,
        Status::PENDING);
    Task* t2 = new Task(
        102,
        1,
        "Practice DSA",
        "Solve Graph Problems",
        "06-08-2026",
        Priority::MEDIUM,
        Status::IN_PROGRESS);
    Task* t3 = new Task(
        103,
        2,
        "System Design",
        "Read HLD Notes",
        "10-08-2026",
        Priority::LOW,
        Status::COMPLETED);
    manager.addTask(t1);
    manager.addTask(t2);
    manager.addTask(t3);
    cout << "Tasks of User 1\n";
    manager.displayTasks(manager.getTasksByUser(1));
    cout << "\nHigh Priority Tasks\n";
    manager.displayTasks(manager.getTasksByPriority(Priority::HIGH));
    manager.changeStatus(101, Status::COMPLETED);
    manager.changePriority(102, Priority::HIGH);
    cout << "\nAfter Updates\n";
    manager.displayTasks(manager.getTasksByUser(1));
    manager.deleteTask(102);
    cout << "\nAfter Deleting Task 102\n";
    manager.displayTasks(manager.getTasksByUser(1));
    return 0;
}