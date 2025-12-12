#include "socialnetworkwindow.h"
#include "ui_socialnetworkwindow.h"
#include <QMessageBox>
#include <QString>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>

SocialNetworkWindow::SocialNetworkWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SocialNetworkWindow)
    , loggedInUser_(nullptr)
    , displayedUser_(nullptr)
{
    ui->setupUi(this);

    SaraSphere_.readUsers("users.txt");
    SaraSphere_.readPosts("posts.txt");
    setupPostDisplays();

    connect(ui->loginButton, &QPushButton::clicked, this, &SocialNetworkWindow::handleLogin);
    connect(ui->backButton, &QPushButton::clicked, this, &SocialNetworkWindow::handleBackToProfile);
    connect(ui->postButton, &QPushButton::clicked, this, &SocialNetworkWindow::handleAddPost);
    connect(ui->friendButton, &QPushButton::clicked, this, &SocialNetworkWindow::handleAddFriend);
    connect(ui->friendsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::handleFriendClick);
    connect(ui->suggestionsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::handleSuggestedFriendAdd);

    display();
}

SocialNetworkWindow::~SocialNetworkWindow()
{
    delete ui;
}

void SocialNetworkWindow::setupPostDisplays() {
    postDisplays_.resize(5);

    postDisplays_[0].label = ui->postsLabel;
    postDisplays_[0].likeButton = ui->likeButton;
    postDisplays_[0].dislikeButton = ui->dislikeButton;
    postDisplays_[0].laughButton = ui->laughButton;
    postDisplays_[0].reactionsButton = ui->reactionsButton;
    postDisplays_[0].reactionsTable = ui->reactionsTable;
    postDisplays_[0].post = nullptr;

    ui->reactionsTable->setColumnCount(2);
    ui->reactionsTable->setHorizontalHeaderLabels(QStringList() << "User" << "Reaction");
    ui->reactionsTable->setMinimumHeight(150);
    ui->reactionsTable->setMaximumHeight(300);
    ui->reactionsTable->horizontalHeader()->setStretchLastSection(true);
    ui->reactionsTable->setVisible(false);

    postDisplays_[1].label = ui->postsLabel_2;
    postDisplays_[1].likeButton = ui->likeButton_2;
    postDisplays_[1].dislikeButton = ui->dislikeButton_2;
    postDisplays_[1].laughButton = ui->laughButton_2;
    postDisplays_[1].reactionsButton = ui->reactionsButton_2;
    postDisplays_[1].reactionsTable = ui->reactionsTable_2;
    postDisplays_[1].post = nullptr;

    ui->reactionsTable_2->setColumnCount(2);
    ui->reactionsTable_2->setHorizontalHeaderLabels(QStringList() << "User" << "Reaction");
    ui->reactionsTable_2->setMinimumHeight(150);
    ui->reactionsTable_2->setMaximumHeight(300);
    ui->reactionsTable_2->horizontalHeader()->setStretchLastSection(true);
    ui->reactionsTable_2->setVisible(false);

    postDisplays_[2].label = ui->postsLabel_3;
    postDisplays_[2].likeButton = ui->likeButton_3;
    postDisplays_[2].dislikeButton = ui->dislikeButton_3;
    postDisplays_[2].laughButton = ui->laughButton_3;
    postDisplays_[2].reactionsButton = ui->reactionsButton_3;
    postDisplays_[2].reactionsTable = ui->reactionsTable_3;
    postDisplays_[2].post = nullptr;

    ui->reactionsTable_3->setColumnCount(2);
    ui->reactionsTable_3->setHorizontalHeaderLabels(QStringList() << "User" << "Reaction");
    ui->reactionsTable_3->setMinimumHeight(150);
    ui->reactionsTable_3->setMaximumHeight(300);
    ui->reactionsTable_3->horizontalHeader()->setStretchLastSection(true);
    ui->reactionsTable_3->setVisible(false);

    postDisplays_[3].label = ui->postsLabel_4;
    postDisplays_[3].likeButton = ui->likeButton_4;
    postDisplays_[3].dislikeButton = ui->dislikeButton_4;
    postDisplays_[3].laughButton = ui->laughButton_4;
    postDisplays_[3].reactionsButton = ui->reactionsButton_4;
    postDisplays_[3].reactionsTable = ui->reactionsTable_4;
    postDisplays_[3].post = nullptr;

    ui->reactionsTable_4->setColumnCount(2);
    ui->reactionsTable_4->setHorizontalHeaderLabels(QStringList() << "User" << "Reaction");
    ui->reactionsTable_4->setMinimumHeight(150);
    ui->reactionsTable_4->setMaximumHeight(300);
    ui->reactionsTable_4->horizontalHeader()->setStretchLastSection(true);
    ui->reactionsTable_4->setVisible(false);

    postDisplays_[4].label = ui->postsLabel_5;
    postDisplays_[4].likeButton = ui->likeButton_5;
    postDisplays_[4].dislikeButton = ui->dislikeButton_5;
    postDisplays_[4].laughButton = ui->laughButton_5;
    postDisplays_[4].reactionsButton = ui->reactionsButton_5;
    postDisplays_[4].reactionsTable = ui->reactionsTable_5;
    postDisplays_[4].post = nullptr;

    ui->reactionsTable_5->setColumnCount(2);
    ui->reactionsTable_5->setHorizontalHeaderLabels(QStringList() << "User" << "Reaction");
    ui->reactionsTable_5->setMinimumHeight(150);
    ui->reactionsTable_5->setMaximumHeight(300);
    ui->reactionsTable_5->horizontalHeader()->setStretchLastSection(true);
    ui->reactionsTable_5->setVisible(false);

    // Connect signals
    for (int i = 0; i < 5; i++) {
        PostDisplay& pd = postDisplays_[i];

        if (!pd.label || !pd.likeButton || !pd.dislikeButton ||
            !pd.laughButton || !pd.reactionsButton || !pd.reactionsTable) {
            continue;
        }

        connect(pd.likeButton, &QPushButton::clicked, [this, i]() {
            if (postDisplays_[i].post) {
                handleReaction(postDisplays_[i].post, "like");
            }
        });

        connect(pd.dislikeButton, &QPushButton::clicked, [this, i]() {
            if (postDisplays_[i].post) {
                handleReaction(postDisplays_[i].post, "dislike");
            }
        });

        connect(pd.laughButton, &QPushButton::clicked, [this, i]() {
            if (postDisplays_[i].post) {
                handleReaction(postDisplays_[i].post, "laugh");
            }
        });

        connect(pd.reactionsButton, &QPushButton::clicked, [this, i]() {
            handleViewReactions(i);
        });

        pd.label->setVisible(false);
        pd.likeButton->setVisible(false);
        pd.dislikeButton->setVisible(false);
        pd.laughButton->setVisible(false);
        pd.reactionsButton->setVisible(false);
        pd.reactionsTable->setVisible(false);
    }
}

void SocialNetworkWindow::display() {
    if (loggedInUser_ == nullptr) {
        displayLoginPage();
    } else {
        displayProfilePage();
    }
}

void SocialNetworkWindow::displayLoginPage() {
    ui->loginLabel->setVisible(true);
    ui->loginBox->setVisible(true);
    ui->loginButton->setVisible(true);

    ui->profileLabel->setVisible(false);
    ui->friendsTable->setVisible(false);
    ui->backButton->setVisible(false);
    ui->friendButton->setVisible(false);
    ui->postBox->setVisible(false);
    ui->postButton->setVisible(false);
    ui->suggestionsTable->setVisible(false);

    for (PostDisplay& pd : postDisplays_) {
        pd.label->setVisible(false);
        pd.likeButton->setVisible(false);
        pd.dislikeButton->setVisible(false);
        pd.laughButton->setVisible(false);
        pd.reactionsButton->setVisible(false);
        pd.reactionsTable->setVisible(false);
    }
}

void SocialNetworkWindow::displayProfilePage() {
    ui->loginLabel->setVisible(false);
    ui->loginBox->setVisible(false);
    ui->loginButton->setVisible(false);

    ui->profileLabel->setVisible(true);
    ui->friendsTable->setVisible(true);
    ui->postBox->setVisible(true);
    ui->postButton->setVisible(true);
    ui->suggestionsTable->setVisible(true);

    if (displayedUser_ == loggedInUser_) {
        ui->backButton->setVisible(false);
        ui->friendButton->setVisible(false);
    } else {
        ui->backButton->setVisible(true);
        ui->friendButton->setVisible(true);
    }

    ui->profileLabel->setText(QString::fromStdString(displayedUser_->getName()));
    updateFriendsList();
    updatePostsList();
    updateFriendSuggestions();
}

void SocialNetworkWindow::handleLogin() {
    QString name = ui->loginBox->toPlainText();
    int userId = SaraSphere_.getId(name.toStdString());

    if (userId == -1) {
        ui->loginBox->clear();
        ui->loginLabel->setText("Enter Valid User Name");
        return;
    }

    loggedInUser_ = SaraSphere_.getUser(userId);
    displayedUser_ = loggedInUser_;
    ui->loginBox->clear();
    display();
}

void SocialNetworkWindow::updateFriendsList()
{
    ui->friendsTable->clear();
    ui->friendsTable->setRowCount(0);
    ui->friendsTable->setColumnCount(1);
    ui->friendsTable->setHorizontalHeaderLabels(QStringList() << "Friends");

    std::set<int>& friends = displayedUser_->getFriends();
    int row = 0;

    for (int friendId : friends) {
        User* friendUser = SaraSphere_.getUser(friendId);
        if (friendUser) {
            ui->friendsTable->insertRow(row);
            QTableWidgetItem* item = new QTableWidgetItem(QString::fromStdString(friendUser->getName()));
            item->setData(Qt::UserRole, friendId);
            ui->friendsTable->setItem(row, 0, item);
            row++;
        }
    }

    ui->friendsTable->resizeColumnsToContents();
}

void SocialNetworkWindow::updatePostsList()
{
    int displayedUserId = displayedUser_->getId();
    std::vector<Post*> posts = SaraSphere_.getPosts(displayedUserId);

    for (PostDisplay& pd : postDisplays_) {
        pd.label->setVisible(false);
        pd.likeButton->setVisible(false);
        pd.dislikeButton->setVisible(false);
        pd.laughButton->setVisible(false);
        pd.reactionsButton->setVisible(false);
        pd.reactionsTable->setVisible(false);
        pd.post = nullptr;
    }

    if (posts.empty()) {
        postDisplays_[0].label->setText("No posts available.");
        postDisplays_[0].label->setVisible(true);
        return;
    }

    int numToDisplay = (posts.size() > 5) ? 5 : posts.size();
    int startIndex = posts.size() - numToDisplay;

    int displayIndex = 0;
    for (int i = posts.size() - 1; i >= startIndex; i--) {
        Post* post = posts[i];
        PostDisplay& pd = postDisplays_[displayIndex];

        pd.post = post;
        pd.label->setText(QString::fromStdString(SaraSphere_.postDisplayString(post)));
        pd.label->setVisible(true);
        pd.likeButton->setVisible(true);
        pd.dislikeButton->setVisible(true);
        pd.laughButton->setVisible(true);
        pd.reactionsButton->setVisible(true);

        displayIndex++;
    }
}

void SocialNetworkWindow::updateFriendSuggestions()
{
    ui->suggestionsTable->clear();
    ui->suggestionsTable->setRowCount(0);
    ui->suggestionsTable->setColumnCount(2);
    ui->suggestionsTable->setHorizontalHeaderLabels(QStringList() << "Suggested Friends" << "Add");

    int score;
    std::vector<int> suggestions = SaraSphere_.suggestFriends(loggedInUser_->getId(), score);

    int row = 0;
    for (int suggestedId : suggestions) {
        User* suggestedUser = SaraSphere_.getUser(suggestedId);
        if (suggestedUser) {
            ui->suggestionsTable->insertRow(row);

            QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(suggestedUser->getName()));
            nameItem->setData(Qt::UserRole, suggestedId);
            ui->suggestionsTable->setItem(row, 0, nameItem);

            QTableWidgetItem* addItem = new QTableWidgetItem("Add Friend");
            addItem->setData(Qt::UserRole, suggestedId);
            ui->suggestionsTable->setItem(row, 1, addItem);

            row++;
        }
    }

    ui->suggestionsTable->resizeColumnsToContents();
}

void SocialNetworkWindow::handleFriendClick(int row, int column)
{
    QTableWidgetItem* item = ui->friendsTable->item(row, 0);
    if (item) {
        int friendId = item->data(Qt::UserRole).toInt();
        displayedUser_ = SaraSphere_.getUser(friendId);
        display();
    }
}

void SocialNetworkWindow::handleSuggestedFriendAdd(int row, int column)
{
    if (column == 1) {
        QTableWidgetItem* item = ui->suggestionsTable->item(row, 1);
        if (item) {
            int friendId = item->data(Qt::UserRole).toInt();
            User* friendUser = SaraSphere_.getUser(friendId);

            if (friendUser) {
                SaraSphere_.addConnection(loggedInUser_->getName(), friendUser->getName());
                saveData();
                display();
            }
        }
    }
}

void SocialNetworkWindow::handleAddFriend()
{
    if (displayedUser_ != loggedInUser_) {
        SaraSphere_.addConnection(loggedInUser_->getName(), displayedUser_->getName());
        saveData();
        display();
    }
}

void SocialNetworkWindow::handleBackToProfile()
{
    displayedUser_ = loggedInUser_;
    display();
}

void SocialNetworkWindow::handleAddPost()
{
    QString postText = ui->postBox->toPlainText().trimmed();

    Post* newPost = new Post(displayedUser_->getId(), loggedInUser_->getId(), postText.toStdString(), 0);
    SaraSphere_.addPost(newPost);

    saveData();
    ui->postBox->clear();
    display();
}

void SocialNetworkWindow::handleReaction(Post* post, const std::string& reactionType) {
    if (!post) return;

    post->addReaction(loggedInUser_->getId(), reactionType);

    for (PostDisplay& pd : postDisplays_) {
        if (pd.post == post) {
            if (pd.reactionsTable->isVisible()) {
                for (int i = 0; i < postDisplays_.size(); i++) {
                    if (&postDisplays_[i] == &pd) {
                        updateReactionsTable(i);
                        break;
                    }
                }
            }
            break;
        }
    }

    saveData();
}

void SocialNetworkWindow::handleViewReactions(int postIndex) {
    if (postIndex < 0 || postIndex >= postDisplays_.size()) return;

    PostDisplay& pd = postDisplays_[postIndex];
    if (!pd.post) return;

    bool isVisible = pd.reactionsTable->isVisible();
    pd.reactionsTable->setVisible(!isVisible);

    if (!isVisible) {
        updateReactionsTable(postIndex);
        pd.reactionsButton->setText("Hide");
    } else {
        pd.reactionsButton->setText("View Reactions");
    }
}

void SocialNetworkWindow::updateReactionsTable(int postIndex) {
    PostDisplay& pd = postDisplays_[postIndex];
    pd.reactionsTable->setRowCount(0);

    std::vector<std::pair<int, std::string>> reactions = pd.post->getReactions();

    if (reactions.empty()) {
        pd.reactionsTable->setRowCount(1);
        QTableWidgetItem* noReactionsItem = new QTableWidgetItem("No reactions yet");
        noReactionsItem->setTextAlignment(Qt::AlignCenter);
        pd.reactionsTable->setItem(0, 0, noReactionsItem);
        pd.reactionsTable->setSpan(0, 0, 1, 2);
        return;
    }

    int row = 0;
    for (const auto& reaction : reactions) {
        User* user = SaraSphere_.getUser(reaction.first);

        if (user) {
            pd.reactionsTable->insertRow(row);

            QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(user->getName()));
            pd.reactionsTable->setItem(row, 0, nameItem);

            QString emoji = (reaction.second == "like") ? "❤️" :
                                (reaction.second == "dislike") ? "👎" : "😂";
            QTableWidgetItem* reactionItem = new QTableWidgetItem(emoji);
            pd.reactionsTable->setItem(row, 1, reactionItem);

            row++;
        }
    }

    pd.reactionsTable->resizeColumnsToContents();
}

void SocialNetworkWindow::saveData()
{
    SaraSphere_.writeUsers("users.txt");
    SaraSphere_.writePosts("posts.txt");
}
