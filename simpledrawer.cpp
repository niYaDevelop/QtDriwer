#include "SimpleDrawer.h"
#include <QApplication>
#include <QMouseEvent>
#include <QScreen>

SimpleDrawer::SimpleDrawer(QWidget *parentWindow)
    : QWidget(nullptr, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
    , m_mainWindow(parentWindow)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_AlwaysStackOnTop);

    // Устанавливаем фиксированную ширину
    setFixedWidth(200);

    // Стиль: белый фон + тень справа
    setStyleSheet("background: white; border-right: 1px solid #ccc;");

    // Устанавливаем обработчик кликов по всему приложению
    qApp->installEventFilter(this);
}

void SimpleDrawer::setContent(QWidget *content)
{
    if (!content) return;
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(content);
}

void SimpleDrawer::showDrawer()
{
    if (!m_mainWindow || !m_mainWindow->isVisible()) return;

    QRect mainGeo = m_mainWindow->geometry();
    int x = mainGeo.left();               // ← начинаем от левого края окна
    int y = mainGeo.top();
    int h = mainGeo.height();

    // Ограничиваем по экрану (на случай, если окно у края)
    QRect screen = m_mainWindow->screen()->availableGeometry();
    h = qMin(h, screen.bottom() - y);

    // Убедимся, что drawer не выходит за правую границу экрана
    int actualWidth = qMin(width(), screen.right() - x);
    setFixedWidth(actualWidth); // или просто обрезать, если ширина фиксирована

    setGeometry(x, y, actualWidth, h);
    show();
    raise();
    activateWindow();
}

void SimpleDrawer::hideDrawer()
{
    hide();
}

bool SimpleDrawer::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress && isVisible()) {
        QMouseEvent *me = static_cast<QMouseEvent*>(event);
        QPoint globalPos = me->globalPos();

        // Проверяем: клик внутри drawer'а?
        if (geometry().contains(globalPos)) {
            return false; // внутри — игнорируем
        }

        // Клик внутри главного окна? Тоже не закрываем (опционально)
        // Если хотите закрывать даже при клике в главное окно — удалите эту проверку
        // if (m_mainWindow && m_mainWindow->geometry().contains(globalPos)) {
        //     return false;
        // }

        // Клик вне drawer'а и вне главного окна → закрываем
        hideDrawer();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}
