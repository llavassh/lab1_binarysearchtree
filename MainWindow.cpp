#include "MainWindow.h"

#include <QComboBox>
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    refreshTree();
}

void MainWindow::setupUi()
{
    setWindowTitle("Бинарное дерево поиска");
    resize(1050, 720);

    auto *central = new QWidget(this); 
    auto *rootLayout = new QVBoxLayout(central);

    auto *title = new QLabel("Бинарное дерево поиска");
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    rootLayout->addWidget(title);

    auto *controls = new QHBoxLayout();
    valueInput = new QLineEdit();
    valueInput->setPlaceholderText("Целое число");
    valueInput->setMaximumWidth(180);

    auto *insertButton = new QPushButton("Добавить");
    auto *findButton = new QPushButton("Найти");
    auto *removeButton = new QPushButton("Удалить");
    controls->addWidget(new QLabel("Значение:"));
    controls->addWidget(valueInput);
    controls->addWidget(insertButton);
    controls->addWidget(findButton);
    controls->addWidget(removeButton);
    controls->addStretch();
    rootLayout->addLayout(controls);

    auto *operations = new QHBoxLayout();
    auto *balanceButton = new QPushButton("Балансировать");
    auto *doubleButton = new QPushButton("Map: x2");
    auto *evenButton = new QPushButton("Where: чётные");
    auto *sumButton = new QPushButton("Reduce: сумма");
    operations->addWidget(balanceButton);
    operations->addWidget(doubleButton);
    operations->addWidget(evenButton);
    operations->addWidget(sumButton);
    operations->addStretch();
    rootLayout->addLayout(operations);

    auto *traversalLayout = new QHBoxLayout();
    traversalLayout->addWidget(new QLabel("Обход:"));
    traversalCombo = new QComboBox();
    traversalCombo->addItem("КЛП (KLR)", "KLR");
    traversalCombo->addItem("КПЛ (KRL)", "KRL");
    traversalCombo->addItem("ЛКП (LKR)", "LKR");
    traversalCombo->addItem("ПКЛ (RKL)", "RKL");
    traversalCombo->addItem("ЛПК (LRK)", "LRK");
    traversalCombo->addItem("ПЛК (RLK)", "RLK");
    auto *traversalButton = new QPushButton("Выполнить обход");
    sizeLabel = new QLabel();
    traversalLayout->addWidget(traversalCombo);
    traversalLayout->addWidget(traversalButton);
    traversalLayout->addStretch();
    traversalLayout->addWidget(sizeLabel);
    rootLayout->addLayout(traversalLayout);

    auto *contentLayout = new QHBoxLayout();
    scene = new QGraphicsScene(this);
    treeView = new QGraphicsView(scene);
    treeView->setRenderHint(QPainter::Antialiasing);
    treeView->setMinimumHeight(390);
    treeView->setBackgroundBrush(QColor("#fafafa"));
    contentLayout->addWidget(treeView, 3);

    output = new QPlainTextEdit();
    output->setReadOnly(true);
    output->setPlaceholderText("Здесь появятся результаты операций...");
    output->setMaximumWidth(300);
    contentLayout->addWidget(output, 1);
    rootLayout->addLayout(contentLayout);

    statusLabel = new QLabel("Готово");
    statusLabel->setMinimumHeight(28);
    rootLayout->addWidget(statusLabel);

    setCentralWidget(central);

    connect(insertButton, &QPushButton::clicked, this, &MainWindow::insertValue);
    connect(findButton, &QPushButton::clicked, this, &MainWindow::findValue);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeValue);
    connect(balanceButton, &QPushButton::clicked, this, &MainWindow::balanceTree);
    connect(doubleButton, &QPushButton::clicked, this, &MainWindow::doubleValues);
    connect(evenButton, &QPushButton::clicked, this, &MainWindow::filterEven);
    connect(sumButton, &QPushButton::clicked, this, &MainWindow::calculateSum);
    connect(traversalButton, &QPushButton::clicked, this, &MainWindow::showTraversal);
    connect(valueInput, &QLineEdit::returnPressed, this, &MainWindow::insertValue);
}

bool MainWindow::readInput(int &value)
{
    bool ok = false;
    value = valueInput->text().trimmed().toInt(&ok);
    if (!ok) {
        setStatus("Введите корректное целое число.", true);
        valueInput->setFocus();
        valueInput->selectAll();
    }
    return ok;
}

void MainWindow::setStatus(const QString &message, bool isError)
{
    statusLabel->setText(message);
    statusLabel->setStyleSheet(isError ? "color: #b42318;" : "color: #247a3d;");
}

void MainWindow::insertValue()
{
    int value = 0;
    if (!readInput(value))
        return;

    if (tree.Insert(value)) {
        output->appendPlainText(QString("Добавлено: %1").arg(value));
        setStatus(QString("Элемент %1 добавлен.").arg(value));
    } else {
        setStatus(QString("Элемент %1 уже есть в дереве.").arg(value), true);
    }
    refreshTree();
    valueInput->clear();
    valueInput->setFocus();
}

void MainWindow::findValue()
{
    int value = 0;
    if (!readInput(value))
        return;

    const bool found = tree.Find(value);
    output->appendPlainText(QString("Поиск %1: %2").arg(value).arg(found ? "найден" : "не найден"));
    setStatus(found ? QString("Элемент %1 найден.").arg(value) : QString("Элемент %1 не найден.").arg(value), !found);
}

void MainWindow::removeValue()
{
    int value = 0;
    if (!readInput(value))
        return;

    if (tree.Remove(value)) {
        output->appendPlainText(QString("Удалён: %1").arg(value));
        setStatus(QString("Элемент %1 удалён.").arg(value));
    } else {
        setStatus(QString("Элемент %1 не найден, удалять нечего.").arg(value), true);
    }
    refreshTree();
    valueInput->clear();
}

void MainWindow::balanceTree()
{
    tree = tree.Balance();
    output->appendPlainText("Выполнена балансировка дерева.");
    setStatus("Дерево сбалансировано.");
    refreshTree();
}

void MainWindow::appendValue(const int &value, QStringList &values)
{
    values.append(QString::number(value));
}

void MainWindow::showTraversal()
{
    QStringList values;
    const QString order = traversalCombo->currentData().toString();
    tree.ThreadAndTraverse(order.toStdString(), &MainWindow::appendValue, values);

    output->appendPlainText(QString("Обход %1: %2").arg(order, values.join(", ")));
    setStatus(QString("Обход завершён. Получено элементов: %1").arg(values.size()));
}

int MainWindow::doubleValue(const int &value)
{
    return value * 2;
}

bool MainWindow::isEven(const int &value)
{
    return value % 2 == 0;
}

int MainWindow::sumValues(const int &a, const int &b)
{
    return a + b;
}

void MainWindow::doubleValues()
{
    tree = tree.Map(&MainWindow::doubleValue);
    output->appendPlainText("Map: все значения умножены на 2.");
    setStatus("Операция Map выполнена.");
    refreshTree();
}

void MainWindow::filterEven()
{
    tree = tree.Where(&MainWindow::isEven);
    output->appendPlainText("Where: оставлены только чётные значения.");
    setStatus("Фильтрация завершена.");
    refreshTree();
}

void MainWindow::calculateSum()
{
    const int sum = tree.Reduce(0, &MainWindow::sumValues);
    output->appendPlainText(QString("Reduce: сумма элементов = %1").arg(sum));
    setStatus(QString("Сумма элементов: %1").arg(sum));
}

std::unique_ptr<MainWindow::VisualNode>
MainWindow::parseSerializedTree(const QString &serialized, qsizetype &position)
{
    if (position >= serialized.size() || serialized[position] != '{')
        return nullptr;

    ++position;
    const qsizetype valueStart = position;
    while (position < serialized.size() && serialized[position] != '}')
        ++position;

    if (position >= serialized.size())
        return nullptr;

    bool ok = false;
    const int value = serialized.mid(valueStart, position - valueStart).toInt(&ok);
    if (!ok)
        return nullptr;
    ++position;

    auto node = std::make_unique<VisualNode>();
    node->value = value;

    if (position >= serialized.size() || serialized[position] != '(')
        return node;
    ++position;
    node->left = parseSerializedTree(serialized, position);

    if (position < serialized.size() && serialized[position] == ')')
        ++position;

    if (position < serialized.size() && serialized[position] == '[') {
        ++position;
        node->right = parseSerializedTree(serialized, position);
        if (position < serialized.size() && serialized[position] == ']')
            ++position;
    }
    return node;
}

void MainWindow::drawNode(const VisualNode *node, qreal x, qreal y, qreal horizontalOffset)
{
    if (!node)
        return;

    constexpr qreal radius = 22.0;
    const qreal childY = y + 85.0;
    const qreal nextOffset = std::max<qreal>(38.0, horizontalOffset / 2.0);

    if (node->left) {
        scene->addLine(x, y + radius, x - horizontalOffset, childY - radius,
                       QPen(QColor("#64748b"), 2));
        drawNode(node->left.get(), x - horizontalOffset, childY, nextOffset);
    }
    if (node->right) {
        scene->addLine(x, y + radius, x + horizontalOffset, childY - radius,
                       QPen(QColor("#64748b"), 2));
        drawNode(node->right.get(), x + horizontalOffset, childY, nextOffset);
    }

    auto *circle = scene->addEllipse(x - radius, y - radius, radius * 2, radius * 2,
                                     QPen(QColor("#1d4ed8"), 2),
                                     QBrush(QColor("#dbeafe")));
    circle->setZValue(1);

    auto *text = scene->addText(QString::number(node->value));
    text->setDefaultTextColor(QColor("#172554"));
    QFont font = text->font();
    font.setBold(true);
    text->setFont(font);
    const QRectF bounds = text->boundingRect();
    text->setPos(x - bounds.width() / 2, y - bounds.height() / 2);
    text->setZValue(2);
}

void MainWindow::refreshTree()
{
    scene->clear();
    sizeLabel->setText(QString("Размер: %1").arg(tree.GetSize()));

    if (tree.IsEmpty()) {
        scene->addText("Дерево пусто")->setPos(20, 20);
        scene->setSceneRect(0, 0, 500, 250);
        return;
    }

    const QString serialized = QString::fromStdString(tree.ToString("{K}(L)[R]"));
    qsizetype position = 0;
    auto visualRoot = parseSerializedTree(serialized, position);

    if (!visualRoot) {
        scene->addText("Не удалось построить визуализацию дерева")->setPos(20, 20);
        return;
    }

    const qreal width = std::max<qreal>(600.0, tree.GetSize() * 75.0);
    drawNode(visualRoot.get(), width / 2.0, 45.0, width / 4.0);
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-35, -25, 35, 35));
    treeView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}
