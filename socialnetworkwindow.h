#ifndef SOCIALNETWORKWINDOW_H
#define SOCIALNETWORKWINDOW_H

#include <QMainWindow>
#include "network.h"
#include "user.h"
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class SocialNetworkWindow;
}
QT_END_NAMESPACE

class SocialNetworkWindow : public QMainWindow
{
    Q_OBJECT

public:
    SocialNetworkWindow(QWidget *parent = nullptr);
    ~SocialNetworkWindow();

private:
    Ui::SocialNetworkWindow *ui;

    Network SaraSphere_;
    User* loggedInUser_;
    User* displayedUser_;

    void display();
    void displayLoginPage();
    void displayProfilePage();

    void handleLogin();
    void handleAddFriend();
    void handleFriendClick(int row, int column);
    void handleBackToProfile();
    void handleAddPost();
    void handleSuggestedFriendAdd(int row, int column);

    void updateFriendsList();
    void updatePostsList();
    void updateFriendSuggestions();
    void saveData();

    struct PostDisplay {
        QLabel* label;
        QPushButton* likeButton;
        QPushButton* dislikeButton;
        QPushButton* laughButton;
        QPushButton* reactionsButton;
        QTableWidget* reactionsTable;
        Post* post;
    };

    std::vector<PostDisplay> postDisplays_;

    void setupPostDisplays();
    void handleReaction(Post* post, const std::string& reactionType);
    void handleViewReactions(int postIndex);
    void updatePostDisplay(PostDisplay& display);
    void updateReactionsTable(int postIndex);

};
#endif // SOCIALNETWORKWINDOW_H
