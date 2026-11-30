#pragma once

#include <QMainWindow>
#include <QStringList>

#include <memory>

class QComboBox;
class QGraphicsScene;
class QGraphicsView;
class QLabel;
class QLineEdit;
class QPushButton;
class QPlainTextEdit;

#include "BinarySearchTree.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    BinarySearchTree<int> tree;

    QLineEdit *valueInput = nullptr;
    QLabel *statusLabel = nullptr;
    QLabel *sizeLabel = nullptr;
    QComboBox *traversalCombo = nullptr;
    QGraphicsScene *scene = nullptr;
    QGraphicsView *treeView = nullptr;
    QPlainTextEdit *output = nullptr;

    void setupUi();
    void refreshTree();
    void setStatus(const QString &message, bool isError = false);
    bool readInput(int &value);

    void insertValue();
    void findValue();
    void removeValue();
    void balanceTree();
    void showTraversal();
    void doubleValues();
    void filterEven();
    void calculateSum();

    static void appendValue(const int &value, QStringList &values);
    static int doubleValue(const int &value);
    static bool isEven(const int &value);
    static int sumValues(const int &a, const int &b);

    struct VisualNode {
        int value = 0;
        std::unique_ptr<VisualNode> left;
        std::unique_ptr<VisualNode> right;
    };

    std::unique_ptr<VisualNode> parseSerializedTree(const QString &serialized, qsizetype &position);
    void drawNode(const VisualNode *node, qreal x, qreal y, qreal horizontalOffset);
};
