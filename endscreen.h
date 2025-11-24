#ifndef ENDSCREEN_H
#define ENDSCREEN_H

#include <QWidget>
#include "startmenu.h"
#include <qstringlistmodel.h>
#include "infobox.h"

namespace Ui {
class EndScreen;
}

class EndScreen : public QWidget
{
    Q_OBJECT

public:
    explicit EndScreen(QWidget *parent = nullptr, int percentage = 100, QStringList* wrongWords = nullptr, QTime* remainigTime = nullptr, QString text = "");
    ~EndScreen();
private slots:
    void onButtonPress();
    void onItemDoubleClicked(const QModelIndex &index);

private:
    Ui::EndScreen *ui;
    QStringListModel* model = new QStringListModel(this);
};

#endif // ENDSCREEN_H
