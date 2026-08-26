#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <string>
using namespace std;
enum class VoteType
{
    UPVOTE,
    DOWNVOTE
};
class Votable
{
public:
    virtual bool upvote(User *voter) = 0;

    virtual bool downvote(User *voter) = 0;

    virtual int getVoteCount() const = 0;

    virtual ~Votable() {}
};
class Commentable
{
public:
    virtual void addComment(Comment *comment) = 0;

    virtual void displayComments() const = 0;

    virtual ~Commentable() {}
};
class User
{
private:
    int id;
    string name;
    string email;
    int reputation;

public:
    User(
        int id,
        const string &name,
        const string &email)
    {
        this->id = id;
        this->name = name;
        this->email = email;
        reputation = 0;
    }

    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    string getEmail() const
    {
        return email;
    }

    int getReputation() const
    {
        return reputation;
    }

    void increaseReputation(int points)
    {
        reputation += points;
    }

    void decreaseReputation(int points)
    {
        reputation -= points;
    }

    void display() const
    {
        cout << "---------------------------------\n";
        cout << "User ID : " << id << endl;
        cout << "Name    : " << name << endl;
        cout << "Email   : " << email << endl;
        cout << "Rep     : " << reputation << endl;
    }
};
class Comment
{
private:
    int id;
    string text;
    User *author;
public:
    Comment(
        int id,
        const string &text,
        User *author)
    {
        this->id = id;
        this->text = text;
        this->author = author;
    }
    int getId() const
    {
        return id;
    }
    string getText() const
    {
        return text;
    }
    User *getAuthor() const
    {
        return author;
    }
    void display() const
    {
        cout << "      "
             << author->getName()
             << " : "
             << text
             << endl;
    }
};
class Vote
{
private:
    User *voter;
    VoteType type;
public:
    Vote(
        User *voter,
        VoteType type)
    {
        this->voter = voter;
        this->type = type;
    }
    User *getVoter() const
    {
        return voter;
    }
    VoteType getType() const
    {
        return type;
    }
};
class Tag
{
private:
    int id;
    string name;
public:
    Tag(
        int id,
        const string &name)
    {
        this->id = id;
        this->name = name;
    }
    int getId() const
    {
        return id;
    }
    string getName() const
    {
        return name;
    }
    void display() const
    {
        cout << "#" << name << " ";
    }
};
class Post : public Votable,
             public Commentable
{
protected:
    int id;
    User *author;
    vector<Comment *> comments;
    vector<Vote *> votes;
public:
    Post(
        int id,
        User *author)
    {
        this->id = id;
        this->author = author;
    }
    virtual ~Post()
    {
        for (Comment *c : comments)
            delete c;
        for (Vote *v : votes)
            delete v;
    }
    int getId() const
    {
        return id;
    }
    User *getAuthor() const
    {
        return author;
    }
    bool hasUserVoted(User *user) const
    {
        for (Vote *vote : votes)
        {
            if (vote->getVoter() == user)
                return true;
        }
        return false;
    }
    void addComment(Comment *comment) override
    {
        comments.push_back(comment);
    }
    void displayComments() const override
    {
        for (Comment *comment : comments)
            comment->display();
    }
    bool upvote(User *voter) override
    {
        if (hasUserVoted(voter))
            return false;
        votes.push_back(
            new Vote(
                voter,
                VoteType::UPVOTE));

        return true;
    }
    bool downvote(User *voter) override
    {
        if (hasUserVoted(voter))
            return false;

        votes.push_back(
            new Vote(
                voter,
                VoteType::DOWNVOTE));

        return true;
    }
    int getVoteCount() const override
    {
        int score = 0;
        for (Vote *vote : votes)
        {
            if (vote->getType() == VoteType::UPVOTE)
                score++;
            else
                score--;
        }
        return score;
    }
};
class ReputationManager
{
public:
    static void questionUpvote(User *user)
    {
        user->increaseReputation(5);
    }
    static void answerUpvote(User *user)
    {
        user->increaseReputation(10);
    }
    static void acceptedAnswer(User *user)
    {
        user->increaseReputation(15);
    }
    static void questionDownvote(User *user)
    {
        user->decreaseReputation(2);
    }
    static void answerDownvote(User *user)
    {
        user->decreaseReputation(2);
    }
};
class NotificationService
{
public:
    static void notify(User *user, const string &message)
    {
        cout << "\n[Notification -> "
             << user->getName()
             << "] "
             << message
             << endl;
    }
};
class Answer : public Post
{
private:
    string body;
    bool accepted;
public:
    Answer(
        int id,
        const string &body,
        User *author)
        : Post(id, author)
    {
        this->body = body;
        accepted = false;
    }
    string getBody() const
    {
        return body;
    }
    bool isAccepted() const
    {
        return accepted;
    }
    void accept()
    {
        accepted = true;
        ReputationManager::acceptedAnswer(author);
        NotificationService::notify(
            author,
            "Your answer has been accepted.");
    }
    bool upvote(User *voter) override
    {
        bool ok = Post::upvote(voter);
        if (ok)
        {
            ReputationManager::answerUpvote(author);
            NotificationService::notify(
                author,
                "Your answer received an upvote.");
        }
        return ok;
    }
    bool downvote(User *voter) override
    {
        bool ok = Post::downvote(voter);

        if (ok)
        {
            ReputationManager::answerDownvote(author);
        }

        return ok;
    }
    void display() const
    {
        cout << "\n    ---------------------------------\n";
        cout << "    Answer ID : " << id << endl;
        cout << "    By        : " << author->getName() << endl;
        cout << "    Votes     : " << getVoteCount() << endl;

        if (accepted)
            cout << "    Status    : ACCEPTED" << endl;

        cout << "\n    " << body << endl;

        if (!comments.empty())
        {
            cout << "\n    Comments\n";
            displayComments();
        }

        cout << "    ---------------------------------\n";
    }
};
class Question : public Post
{
private:
    string title;
    string body;
    vector<Answer *> answers;
    vector<Tag *> tags;
public:
    Question(
        int id,
        const string &title,
        const string &body,
        User *author)
        : Post(id, author)
    {
        this->title = title;
        this->body = body;
    }
    ~Question()
    {
        for (Answer *answer : answers)
            delete answer;
    }
    string getTitle() const
    {
        return title;
    }
    string getBody() const
    {
        return body;
    }
    vector<Answer *> &getAnswers()
    {
        return answers;
    }
    void addTag(Tag *tag)
    {
        tags.push_back(tag);
    }
    void addAnswer(Answer *answer)
    {
        answers.push_back(answer);

        NotificationService::notify(
            author,
            "Someone answered your question.");
    }
    bool acceptAnswer(int answerId)
    {
        for (Answer *answer : answers)
        {
            if (answer->getId() == answerId)
            {
                answer->accept();
                return true;
            }
        }

        return false;
    }
    bool upvote(User *voter) override
    {
        bool ok = Post::upvote(voter);

        if (ok)
        {
            ReputationManager::questionUpvote(author);
            NotificationService::notify(
                author,
                "Your question received an upvote.");
        }

        return ok;
    }
    bool downvote(User *voter) override
    {
        bool ok = Post::downvote(voter);

        if (ok)
        {
            ReputationManager::questionDownvote(author);
        }

        return ok;
    }
    void display() const
    {
        cout << "\n==================================================\n";

        cout << "Question ID : " << id << endl;
        cout << "Author      : " << author->getName() << endl;
        cout << "Votes       : " << getVoteCount() << endl;

        cout << "\nTitle\n";
        cout << title << endl;

        cout << "\nBody\n";
        cout << body << endl;

        if (!tags.empty())
        {
            cout << "\nTags : ";

            for (Tag *tag : tags)
                tag->display();

            cout << endl;
        }

        if (!comments.empty())
        {
            cout << "\nComments\n";
            displayComments();
        }

        cout << "\nAnswers : " << answers.size() << endl;

        for (Answer *answer : answers)
            answer->display();

        cout << "==================================================\n";
    }
};
class SearchService
{
public:
    static vector<Question *> searchByKeyword(
        unordered_map<int, Question *> &questions,
        const string &keyword)
    {
        vector<Question *> result;

        for (auto &entry : questions)
        {
            Question *question = entry.second;

            if (question->getTitle().find(keyword) != string::npos ||
                question->getBody().find(keyword) != string::npos)
            {
                result.push_back(question);
            }
        }

        return result;
    }
};
class StackOverflow
{
private:
    unordered_map<int, User *> users;
    unordered_map<int, Question *> questions;
    unordered_map<string, Tag *> tags;
    static StackOverflow *instance;
    int nextUserId;
    int nextQuestionId;
    int nextAnswerId;
    int nextCommentId;
    int nextTagId;
    StackOverflow()
    {
        nextUserId = 1;
        nextQuestionId = 1;
        nextAnswerId = 1;
        nextCommentId = 1;
        nextTagId = 1;
    }
public:
    static StackOverflow *getInstance()
    {
        if (instance == nullptr)
            instance = new StackOverflow();

        return instance;
    }
    ~StackOverflow()
    {
        for (auto &entry : users)
            delete entry.second;

        for (auto &entry : questions)
            delete entry.second;

        for (auto &entry : tags)
            delete entry.second;
    }
    User *createUser(
        const string &name,
        const string &email)
    {
        User *user = new User(
            nextUserId++,
            name,
            email);

        users[user->getId()] = user;

        return user;
    }
    User *getUser(int userId)
    {
        auto it = users.find(userId);

        if (it == users.end())
            return nullptr;

        return it->second;
    }
    Question *getQuestion(int questionId)
    {
        auto it = questions.find(questionId);

        if (it == questions.end())
            return nullptr;

        return it->second;
    }
    Tag *getOrCreateTag(const string &name)
    {
        auto it = tags.find(name);

        if (it != tags.end())
            return it->second;

        Tag *tag = new Tag(
            nextTagId++,
            name);

        tags[name] = tag;

        return tag;
    }
    Question *askQuestion(
        int userId,
        const string &title,
        const string &body,
        const vector<string> &tagNames)
    {
        User *user = getUser(userId);

        if (user == nullptr)
            return nullptr;

        Question *question = new Question(
            nextQuestionId++,
            title,
            body,
            user);

        for (const string &tagName : tagNames)
        {
            question->addTag(
                getOrCreateTag(tagName));
        }

        questions[question->getId()] = question;

        return question;
    }
    bool answerQuestion(
        int questionId,
        int userId,
        const string &body)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(userId);

        if (question == nullptr || user == nullptr)
            return false;

        Answer *answer = new Answer(
            nextAnswerId++,
            body,
            user);

        question->addAnswer(answer);

        return true;
    }
    bool commentOnQuestion(
        int questionId,
        int userId,
        const string &text)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(userId);

        if (question == nullptr || user == nullptr)
            return false;

        Comment *comment =
            new Comment(
                nextCommentId++,
                text,
                user);

        question->addComment(comment);

        NotificationService::notify(
            question->getAuthor(),
            "Someone commented on your question.");

        return true;
    }
    bool commentOnAnswer(
        int questionId,
        int answerId,
        int userId,
        const string &text)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(userId);

        if (question == nullptr || user == nullptr)
            return false;

        for (Answer *answer : question->getAnswers())
        {
            if (answer->getId() == answerId)
            {
                Comment *comment =
                    new Comment(
                        nextCommentId++,
                        text,
                        user);

                answer->addComment(comment);

                NotificationService::notify(
                    answer->getAuthor(),
                    "Someone commented on your answer.");

                return true;
            }
        }

        return false;
    }
    bool upvoteQuestion(
        int questionId,
        int voterId)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(voterId);

        if (question == nullptr || user == nullptr)
            return false;

        return question->upvote(user);
    }
    bool downvoteQuestion(
        int questionId,
        int voterId)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(voterId);

        if (question == nullptr || user == nullptr)
            return false;

        return question->downvote(user);
    }
    bool upvoteAnswer(
        int questionId,
        int answerId,
        int voterId)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(voterId);

        if (question == nullptr || user == nullptr)
            return false;

        for (Answer *answer : question->getAnswers())
        {
            if (answer->getId() == answerId)
                return answer->upvote(user);
        }

        return false;
    }
    bool downvoteAnswer(
        int questionId,
        int answerId,
        int voterId)
    {
        Question *question = getQuestion(questionId);
        User *user = getUser(voterId);

        if (question == nullptr || user == nullptr)
            return false;

        for (Answer *answer : question->getAnswers())
        {
            if (answer->getId() == answerId)
                return answer->downvote(user);
        }

        return false;
    }
    bool acceptAnswer(
        int questionId,
        int answerId)
    {
        Question *question = getQuestion(questionId);

        if (question == nullptr)
            return false;

        return question->acceptAnswer(answerId);
    }
    void search(
        const string &keyword)
    {
        vector<Question *> result =
            SearchService::searchByKeyword(
                questions,
                keyword);

        if (result.empty())
        {
            cout << "\nNo questions found.\n";
            return;
        }

        for (Question *question : result)
            question->display();
    }
    void displayAllQuestions()
    {
        if (questions.empty())
        {
            cout << "\nNo Questions.\n";
            return;
        }

        for (auto &entry : questions)
            entry.second->display();
    }
    void displayUsers()
    {
        if (users.empty())
        {
            cout << "\nNo Users.\n";
            return;
        }

        for (auto &entry : users)
            entry.second->display();
    }
};
StackOverflow *StackOverflow::instance = nullptr;
int main()
{
    StackOverflow *so = StackOverflow::getInstance();
    while (true)
    {
        cout << "\n================ Stack Overflow ================\n";
        cout << "1. Register User\n";
        cout << "2. Ask Question\n";
        cout << "3. View All Questions\n";
        cout << "4. Search Question\n";
        cout << "5. Answer Question\n";
        cout << "6. Comment on Question\n";
        cout << "7. Comment on Answer\n";
        cout << "8. Upvote Question\n";
        cout << "9. Downvote Question\n";
        cout << "10. Upvote Answer\n";
        cout << "11. Downvote Answer\n";
        cout << "12. Accept Answer\n";
        cout << "13. View Users\n";
        cout << "0. Exit\n";
        int choice;
        cout << "\nEnter Choice : ";
        cin >> choice;
        if (choice == 0)
            break;
        switch (choice)
        {
        case 1:
        {
            string name;
            string email;

            cin.ignore();

            cout << "Name : ";
            getline(cin, name);

            cout << "Email : ";
            getline(cin, email);

            User *user =
                so->createUser(name, email);

            cout << "\nUser Created.\n";
            cout << "User ID : "
                 << user->getId()
                 << endl;

            break;
        }

        case 2:
        {
            int userId;

            string title;
            string body;

            int tagCount;

            vector<string> tags;

            cout << "User ID : ";
            cin >> userId;

            cin.ignore();

            cout << "Title : ";
            getline(cin, title);

            cout << "Body : ";
            getline(cin, body);

            cout << "Number of Tags : ";
            cin >> tagCount;

            cin.ignore();

            while (tagCount--)
            {
                string tag;

                cout << "Tag : ";
                getline(cin, tag);

                tags.push_back(tag);
            }

            Question *question =
                so->askQuestion(
                    userId,
                    title,
                    body,
                    tags);

            if (question)
                cout << "Question Posted.\n";
            else
                cout << "Invalid User.\n";

            break;
        }

        case 3:
        {
            so->displayAllQuestions();
            break;
        }

        case 4:
        {
            string keyword;

            cin.ignore();

            cout << "Keyword : ";
            getline(cin, keyword);

            so->search(keyword);

            break;
        }

        case 5:
        {
            int questionId;
            int userId;

            string answer;

            cout << "Question ID : ";
            cin >> questionId;

            cout << "User ID : ";
            cin >> userId;

            cin.ignore();

            cout << "Answer : ";
            getline(cin, answer);

            if (
                so->answerQuestion(
                    questionId,
                    userId,
                    answer))
                cout << "Answer Added.\n";
            else
                cout << "Failed.\n";

            break;
        }

        case 6:
        {
            int qid;
            int uid;

            string text;

            cout << "Question ID : ";
            cin >> qid;

            cout << "User ID : ";
            cin >> uid;

            cin.ignore();

            cout << "Comment : ";
            getline(cin, text);

            so->commentOnQuestion(
                qid,
                uid,
                text);

            break;
        }

        case 7:
        {
            int qid;
            int aid;
            int uid;

            string text;

            cout << "Question ID : ";
            cin >> qid;

            cout << "Answer ID : ";
            cin >> aid;

            cout << "User ID : ";
            cin >> uid;

            cin.ignore();

            cout << "Comment : ";
            getline(cin, text);

            so->commentOnAnswer(
                qid,
                aid,
                uid,
                text);

            break;
        }

        case 8:
        {
            int qid;
            int uid;

            cout << "Question ID : ";
            cin >> qid;

            cout << "User ID : ";
            cin >> uid;

            so->upvoteQuestion(
                qid,
                uid);

            break;
        }

        case 9:
        {
            int qid;
            int uid;

            cout << "Question ID : ";
            cin >> qid;

            cout << "User ID : ";
            cin >> uid;

            so->downvoteQuestion(
                qid,
                uid);

            break;
        }

        case 10:
        {
            int qid;
            int aid;
            int uid;

            cout << "Question ID : ";
            cin >> qid;

            cout << "Answer ID : ";
            cin >> aid;

            cout << "User ID : ";
            cin >> uid;

            so->upvoteAnswer(
                qid,
                aid,
                uid);

            break;
        }

        case 11:
        {
            int qid;
            int aid;
            int uid;

            cout << "Question ID : ";
            cin >> qid;

            cout << "Answer ID : ";
            cin >> aid;

            cout << "User ID : ";
            cin >> uid;

            so->downvoteAnswer(
                qid,
                aid,
                uid);

            break;
        }

        case 12:
        {
            int qid;
            int aid;

            cout << "Question ID : ";
            cin >> qid;

            cout << "Answer ID : ";
            cin >> aid;

            if (
                so->acceptAnswer(
                    qid,
                    aid))
                cout << "Answer Accepted.\n";
            else
                cout << "Invalid IDs.\n";

            break;
        }

        case 13:
        {
            so->displayUsers();
            break;
        }

        default:
        {
            cout << "Invalid Choice.\n";
        }
        }
    }
    delete so;
    return 0;
}