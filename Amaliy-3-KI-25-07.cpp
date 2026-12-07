// =============================================================
// GUI_KI_25_07 — Uyga vazifa 3: Talabalar baholari jadvali
// KI_25_07 — MAMADALIYEV JAVLONBEK
// Alohida (mustaqil) dastur. Qt Widgets.
// =============================================================

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QListWidget>
#include <QListWidgetItem>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QMessageBox>
#include <QColor>
#include <QStringList>

static QWidget *task3()
{
    QWidget *w = new QWidget;
    auto *name = new QLineEdit; name->setPlaceholderText("Talaba ismi");
    auto *subj = new QLineEdit; subj->setPlaceholderText("Fan nomi");
    auto *grade = new QSpinBox; grade->setRange(0, 100);
    auto *add = new QPushButton("Qo'shish");
    auto *del = new QPushButton("Tanlanganni o'chirish");
    auto *top = new QHBoxLayout;
    top->addWidget(name); top->addWidget(subj); top->addWidget(grade);
    top->addWidget(add); top->addWidget(del);

    auto *table = new QTableWidget(0, 3);
    table->setHorizontalHeaderLabels(QStringList() << "Ism" << "Fan" << "Baho");
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->horizontalHeader()->setStretchLastSection(true);
    auto *avg = new QLabel("O'rtacha baho: 0");
    auto *excellent = new QListWidget;
    excellent->setMinimumWidth(200);

    auto *exBox = new QGroupBox("A'lochilar ro'yxati (86 va yuqori)");
    auto *exLayout = new QVBoxLayout(exBox);
    exLayout->addWidget(excellent);

    auto *mid = new QHBoxLayout;
    mid->addWidget(table, 3); mid->addWidget(exBox, 1);

    auto *root = new QVBoxLayout(w);
    root->addLayout(top); root->addLayout(mid); root->addWidget(avg);

    auto refresh = [=]() {
        double sum = 0; int n = table->rowCount();
        excellent->clear();
        for (int r = 0; r < n; ++r) {
            int g = table->item(r, 2)->text().toInt();
            sum += g;
            if (g >= 86)
                excellent->addItem(table->item(r, 0)->text() + " — "
                                   + table->item(r, 1)->text() + " (" + QString::number(g) + ")");
        }
        avg->setText(QString("O'rtacha baho: %1")
                     .arg(n ? QString::number(sum / n, 'f', 2) : QString("0")));
        if (excellent->count() == 0) {
            QListWidgetItem *ph = new QListWidgetItem("(hali a'lochi yo'q)");
            ph->setForeground(QColor(150, 150, 150));
            excellent->addItem(ph);
        }
    };

    refresh();

    QObject::connect(add, &QPushButton::clicked, [=]() {
        if (name->text().trimmed().isEmpty()) {
            QMessageBox::warning(w, "Ogohlantirish", "Ism ni kiriting."); return;
        }
        int r = table->rowCount(); table->insertRow(r);
        table->setItem(r, 0, new QTableWidgetItem(name->text().trimmed()));
        table->setItem(r, 1, new QTableWidgetItem(subj->text().trimmed()));
        table->setItem(r, 2, new QTableWidgetItem(QString::number(grade->value())));
        name->clear(); subj->clear(); refresh();
    });
    QObject::connect(del, &QPushButton::clicked, [=]() {
        int r = table->currentRow();
        if (r < 0) { QMessageBox::warning(w, "Ogohlantirish", "Satrni tanlang."); return; }
        table->removeRow(r); refresh();
    });
    QObject::connect(table, &QTableWidget::itemSelectionChanged, refresh);
    return w;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget *w = task3();
    w->setWindowTitle("3-vazifa — Talabalar baholari jadvali");
    w->resize(800, 560);
    w->show();
    return app.exec();
}
