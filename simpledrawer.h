#ifndef SIMPLEDRAWER_H
#define SIMPLEDRAWER_H

#include <QWidget>
#include <QVBoxLayout>

class SimpleDrawer : public QWidget
{
    Q_OBJECT

public:
    explicit SimpleDrawer(QWidget *parentWindow = nullptr);
    void setContent(QWidget *content); // передать ваш контейнер (например, с чекбоксами)
    void showDrawer();
    void hideDrawer();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    QWidget *m_mainWindow = nullptr;
};

#endif // SIMPLEDRAWER_H
