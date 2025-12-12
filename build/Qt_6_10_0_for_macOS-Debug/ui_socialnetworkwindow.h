/********************************************************************************
** Form generated from reading UI file 'socialnetworkwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SOCIALNETWORKWINDOW_H
#define UI_SOCIALNETWORKWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SocialNetworkWindow
{
public:
    QWidget *centralwidget;
    QTextEdit *loginBox;
    QPushButton *loginButton;
    QLabel *loginLabel;
    QLabel *profileLabel;
    QTableWidget *friendsTable;
    QLabel *postsLabel;
    QPushButton *backButton;
    QTableWidget *suggestionsTable;
    QTextEdit *postBox;
    QPushButton *postButton;
    QPushButton *friendButton;
    QPushButton *likeButton;
    QPushButton *dislikeButton;
    QPushButton *laughButton;
    QPushButton *reactionsButton;
    QPushButton *laughButton_2;
    QPushButton *likeButton_2;
    QPushButton *dislikeButton_2;
    QLabel *postsLabel_2;
    QPushButton *reactionsButton_2;
    QPushButton *laughButton_3;
    QPushButton *likeButton_3;
    QPushButton *dislikeButton_3;
    QLabel *postsLabel_3;
    QPushButton *reactionsButton_3;
    QPushButton *laughButton_4;
    QPushButton *likeButton_4;
    QPushButton *dislikeButton_4;
    QLabel *postsLabel_4;
    QPushButton *reactionsButton_4;
    QPushButton *laughButton_5;
    QPushButton *likeButton_5;
    QPushButton *dislikeButton_5;
    QLabel *postsLabel_5;
    QPushButton *reactionsButton_5;
    QTableWidget *reactionsTable;
    QTableWidget *reactionsTable_2;
    QTableWidget *reactionsTable_3;
    QTableWidget *reactionsTable_4;
    QTableWidget *reactionsTable_5;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *SocialNetworkWindow)
    {
        if (SocialNetworkWindow->objectName().isEmpty())
            SocialNetworkWindow->setObjectName("SocialNetworkWindow");
        SocialNetworkWindow->resize(800, 600);
        centralwidget = new QWidget(SocialNetworkWindow);
        centralwidget->setObjectName("centralwidget");
        loginBox = new QTextEdit(centralwidget);
        loginBox->setObjectName("loginBox");
        loginBox->setGeometry(QRect(300, 80, 161, 41));
        loginButton = new QPushButton(centralwidget);
        loginButton->setObjectName("loginButton");
        loginButton->setGeometry(QRect(320, 140, 100, 32));
        loginLabel = new QLabel(centralwidget);
        loginLabel->setObjectName("loginLabel");
        loginLabel->setGeometry(QRect(300, 50, 181, 20));
        profileLabel = new QLabel(centralwidget);
        profileLabel->setObjectName("profileLabel");
        profileLabel->setGeometry(QRect(290, 30, 161, 21));
        friendsTable = new QTableWidget(centralwidget);
        friendsTable->setObjectName("friendsTable");
        friendsTable->setGeometry(QRect(30, 420, 341, 141));
        postsLabel = new QLabel(centralwidget);
        postsLabel->setObjectName("postsLabel");
        postsLabel->setGeometry(QRect(30, 70, 531, 41));
        backButton = new QPushButton(centralwidget);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(550, 30, 71, 32));
        QFont font;
        font.setFamilies({QString::fromUtf8(".AppleSystemUIFont")});
        backButton->setFont(font);
        suggestionsTable = new QTableWidget(centralwidget);
        suggestionsTable->setObjectName("suggestionsTable");
        suggestionsTable->setGeometry(QRect(410, 420, 361, 131));
        postBox = new QTextEdit(centralwidget);
        postBox->setObjectName("postBox");
        postBox->setGeometry(QRect(30, 360, 541, 51));
        postButton = new QPushButton(centralwidget);
        postButton->setObjectName("postButton");
        postButton->setGeometry(QRect(590, 370, 100, 32));
        friendButton = new QPushButton(centralwidget);
        friendButton->setObjectName("friendButton");
        friendButton->setGeometry(QRect(420, 30, 100, 32));
        likeButton = new QPushButton(centralwidget);
        likeButton->setObjectName("likeButton");
        likeButton->setGeometry(QRect(560, 60, 51, 31));
        dislikeButton = new QPushButton(centralwidget);
        dislikeButton->setObjectName("dislikeButton");
        dislikeButton->setGeometry(QRect(620, 60, 51, 32));
        laughButton = new QPushButton(centralwidget);
        laughButton->setObjectName("laughButton");
        laughButton->setGeometry(QRect(680, 60, 51, 31));
        reactionsButton = new QPushButton(centralwidget);
        reactionsButton->setObjectName("reactionsButton");
        reactionsButton->setGeometry(QRect(570, 90, 121, 32));
        laughButton_2 = new QPushButton(centralwidget);
        laughButton_2->setObjectName("laughButton_2");
        laughButton_2->setGeometry(QRect(650, 120, 41, 31));
        likeButton_2 = new QPushButton(centralwidget);
        likeButton_2->setObjectName("likeButton_2");
        likeButton_2->setGeometry(QRect(570, 120, 41, 31));
        dislikeButton_2 = new QPushButton(centralwidget);
        dislikeButton_2->setObjectName("dislikeButton_2");
        dislikeButton_2->setGeometry(QRect(610, 120, 41, 32));
        postsLabel_2 = new QLabel(centralwidget);
        postsLabel_2->setObjectName("postsLabel_2");
        postsLabel_2->setGeometry(QRect(30, 130, 541, 41));
        reactionsButton_2 = new QPushButton(centralwidget);
        reactionsButton_2->setObjectName("reactionsButton_2");
        reactionsButton_2->setGeometry(QRect(570, 150, 121, 32));
        laughButton_3 = new QPushButton(centralwidget);
        laughButton_3->setObjectName("laughButton_3");
        laughButton_3->setGeometry(QRect(650, 180, 41, 31));
        likeButton_3 = new QPushButton(centralwidget);
        likeButton_3->setObjectName("likeButton_3");
        likeButton_3->setGeometry(QRect(570, 180, 41, 31));
        dislikeButton_3 = new QPushButton(centralwidget);
        dislikeButton_3->setObjectName("dislikeButton_3");
        dislikeButton_3->setGeometry(QRect(610, 180, 41, 32));
        postsLabel_3 = new QLabel(centralwidget);
        postsLabel_3->setObjectName("postsLabel_3");
        postsLabel_3->setGeometry(QRect(30, 190, 531, 31));
        reactionsButton_3 = new QPushButton(centralwidget);
        reactionsButton_3->setObjectName("reactionsButton_3");
        reactionsButton_3->setGeometry(QRect(570, 210, 121, 32));
        laughButton_4 = new QPushButton(centralwidget);
        laughButton_4->setObjectName("laughButton_4");
        laughButton_4->setGeometry(QRect(650, 240, 41, 31));
        likeButton_4 = new QPushButton(centralwidget);
        likeButton_4->setObjectName("likeButton_4");
        likeButton_4->setGeometry(QRect(570, 240, 41, 31));
        dislikeButton_4 = new QPushButton(centralwidget);
        dislikeButton_4->setObjectName("dislikeButton_4");
        dislikeButton_4->setGeometry(QRect(610, 240, 41, 32));
        postsLabel_4 = new QLabel(centralwidget);
        postsLabel_4->setObjectName("postsLabel_4");
        postsLabel_4->setGeometry(QRect(30, 250, 541, 41));
        reactionsButton_4 = new QPushButton(centralwidget);
        reactionsButton_4->setObjectName("reactionsButton_4");
        reactionsButton_4->setGeometry(QRect(570, 270, 121, 32));
        laughButton_5 = new QPushButton(centralwidget);
        laughButton_5->setObjectName("laughButton_5");
        laughButton_5->setGeometry(QRect(650, 300, 41, 31));
        likeButton_5 = new QPushButton(centralwidget);
        likeButton_5->setObjectName("likeButton_5");
        likeButton_5->setGeometry(QRect(570, 300, 41, 31));
        dislikeButton_5 = new QPushButton(centralwidget);
        dislikeButton_5->setObjectName("dislikeButton_5");
        dislikeButton_5->setGeometry(QRect(610, 300, 41, 32));
        postsLabel_5 = new QLabel(centralwidget);
        postsLabel_5->setObjectName("postsLabel_5");
        postsLabel_5->setGeometry(QRect(30, 310, 541, 41));
        reactionsButton_5 = new QPushButton(centralwidget);
        reactionsButton_5->setObjectName("reactionsButton_5");
        reactionsButton_5->setGeometry(QRect(570, 330, 121, 32));
        reactionsTable = new QTableWidget(centralwidget);
        reactionsTable->setObjectName("reactionsTable");
        reactionsTable->setEnabled(true);
        reactionsTable->setGeometry(QRect(700, 60, 101, 151));
        reactionsTable->setMinimumSize(QSize(101, 0));
        reactionsTable_2 = new QTableWidget(centralwidget);
        reactionsTable_2->setObjectName("reactionsTable_2");
        reactionsTable_2->setGeometry(QRect(700, 120, 91, 151));
        reactionsTable_3 = new QTableWidget(centralwidget);
        reactionsTable_3->setObjectName("reactionsTable_3");
        reactionsTable_3->setGeometry(QRect(700, 180, 91, 151));
        reactionsTable_4 = new QTableWidget(centralwidget);
        reactionsTable_4->setObjectName("reactionsTable_4");
        reactionsTable_4->setGeometry(QRect(700, 240, 91, 151));
        reactionsTable_5 = new QTableWidget(centralwidget);
        reactionsTable_5->setObjectName("reactionsTable_5");
        reactionsTable_5->setGeometry(QRect(700, 300, 91, 151));
        SocialNetworkWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(SocialNetworkWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        SocialNetworkWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(SocialNetworkWindow);
        statusbar->setObjectName("statusbar");
        SocialNetworkWindow->setStatusBar(statusbar);

        retranslateUi(SocialNetworkWindow);

        QMetaObject::connectSlotsByName(SocialNetworkWindow);
    } // setupUi

    void retranslateUi(QMainWindow *SocialNetworkWindow)
    {
        SocialNetworkWindow->setWindowTitle(QCoreApplication::translate("SocialNetworkWindow", "SocialNetworkWindow", nullptr));
        loginButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Login", nullptr));
        loginLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Enter your name:", nullptr));
        profileLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "My Profile", nullptr));
        postsLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "TextLabel", nullptr));
        backButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Back", nullptr));
        postButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Add Post", nullptr));
        friendButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Add Friend", nullptr));
        likeButton->setText(QCoreApplication::translate("SocialNetworkWindow", "\342\235\244\357\270\217", nullptr));
        dislikeButton->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\221\216", nullptr));
        laughButton->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\230\202", nullptr));
        reactionsButton->setText(QCoreApplication::translate("SocialNetworkWindow", "View Reactions", nullptr));
        laughButton_2->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\230\202", nullptr));
        likeButton_2->setText(QCoreApplication::translate("SocialNetworkWindow", "\342\235\244\357\270\217", nullptr));
        dislikeButton_2->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\221\216", nullptr));
        postsLabel_2->setText(QCoreApplication::translate("SocialNetworkWindow", "TextLabel", nullptr));
        reactionsButton_2->setText(QCoreApplication::translate("SocialNetworkWindow", "View Reactions", nullptr));
        laughButton_3->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\230\202", nullptr));
        likeButton_3->setText(QCoreApplication::translate("SocialNetworkWindow", "\342\235\244\357\270\217", nullptr));
        dislikeButton_3->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\221\216", nullptr));
        postsLabel_3->setText(QCoreApplication::translate("SocialNetworkWindow", "TextLabel", nullptr));
        reactionsButton_3->setText(QCoreApplication::translate("SocialNetworkWindow", "View Reactions", nullptr));
        laughButton_4->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\230\202", nullptr));
        likeButton_4->setText(QCoreApplication::translate("SocialNetworkWindow", "\342\235\244\357\270\217", nullptr));
        dislikeButton_4->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\221\216", nullptr));
        postsLabel_4->setText(QCoreApplication::translate("SocialNetworkWindow", "TextLabel", nullptr));
        reactionsButton_4->setText(QCoreApplication::translate("SocialNetworkWindow", "View Reactions", nullptr));
        laughButton_5->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\230\202", nullptr));
        likeButton_5->setText(QCoreApplication::translate("SocialNetworkWindow", "\342\235\244\357\270\217", nullptr));
        dislikeButton_5->setText(QCoreApplication::translate("SocialNetworkWindow", "\360\237\221\216", nullptr));
        postsLabel_5->setText(QCoreApplication::translate("SocialNetworkWindow", "TextLabel", nullptr));
        reactionsButton_5->setText(QCoreApplication::translate("SocialNetworkWindow", "View Reactions", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SocialNetworkWindow: public Ui_SocialNetworkWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SOCIALNETWORKWINDOW_H
