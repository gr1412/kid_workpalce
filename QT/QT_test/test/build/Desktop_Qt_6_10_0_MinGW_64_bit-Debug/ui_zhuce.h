/********************************************************************************
** Form generated from reading UI file 'zhuce.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ZHUCE_H
#define UI_ZHUCE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_zhuce
{
public:
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *id_line;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *user_line;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *psw_line;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *register_btn;
    QPushButton *back_btn;

    void setupUi(QDialog *zhuce)
    {
        if (zhuce->objectName().isEmpty())
            zhuce->setObjectName("zhuce");
        zhuce->resize(400, 300);
        widget = new QWidget(zhuce);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(60, 140, 168, 106));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(widget);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        id_line = new QLineEdit(widget);
        id_line->setObjectName("id_line");

        horizontalLayout->addWidget(id_line);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        horizontalLayout_2->addWidget(label_2);

        user_line = new QLineEdit(widget);
        user_line->setObjectName("user_line");

        horizontalLayout_2->addWidget(user_line);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");

        horizontalLayout_3->addWidget(label_3);

        psw_line = new QLineEdit(widget);
        psw_line->setObjectName("psw_line");

        horizontalLayout_3->addWidget(psw_line);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        register_btn = new QPushButton(widget);
        register_btn->setObjectName("register_btn");

        horizontalLayout_4->addWidget(register_btn);

        back_btn = new QPushButton(widget);
        back_btn->setObjectName("back_btn");

        horizontalLayout_4->addWidget(back_btn);


        verticalLayout->addLayout(horizontalLayout_4);


        retranslateUi(zhuce);

        QMetaObject::connectSlotsByName(zhuce);
    } // setupUi

    void retranslateUi(QDialog *zhuce)
    {
        zhuce->setWindowTitle(QCoreApplication::translate("zhuce", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("zhuce", "\345\255\246\345\217\267", nullptr));
        label_2->setText(QCoreApplication::translate("zhuce", "\350\264\246\345\217\267", nullptr));
        label_3->setText(QCoreApplication::translate("zhuce", "\345\257\206\347\240\201", nullptr));
        register_btn->setText(QCoreApplication::translate("zhuce", "\346\263\250\345\206\214", nullptr));
        back_btn->setText(QCoreApplication::translate("zhuce", "\350\277\224\345\233\236\347\231\273\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class zhuce: public Ui_zhuce {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ZHUCE_H
