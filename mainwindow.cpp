#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "total_pol.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QStandardItemModel>
#include <QPushButton>
#include <QDir>
#include <QPushButton>
#include <QStandardItemModel>
#include <QMessageBox>


List listmain;

vector<ll> colored;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QStandardItemModel *model = new QStandardItemModel(this);
    ui->listView->setModel(model);
    ui->listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onListItemClicked(int index)
{
    QStandardItemModel *model = qobject_cast<QStandardItemModel*>(ui->listView->model());


    if( std::find(colored.begin(),colored.end(),index)!=colored.end()){
        QStandardItem *item = model->item(index);
        QPushButton *button = qobject_cast<QPushButton*>(ui->listView->indexWidget(item->index()));
        if (button) button->setStyleSheet("text-align: left;");

        colored.erase(std::find(colored.begin(),colored.end(),index));
    }
    else{
        colored.push_back(index);
    }

    for(auto t:colored){
        QStandardItem *item = model->item(t);
        QPushButton *button = qobject_cast<QPushButton*>(ui->listView->indexWidget(item->index()));
        if (button) button->setStyleSheet("text-align: left; background-color: lightgreen;");

    }


}

void MainWindow::on_pushButton_clicked()
{
    QString text = ui->lineEdit->text();
    string t = text.toStdString();
    t =  t.erase(t.find_last_not_of(" \t\n\r\f\v") + 1);
    if(text.isEmpty()) return;
    try {
        s0(t);
    } catch (const Error &a) {
        QString message = QString::fromStdString(a.er + " in index") + " " + QString::number(a.in+1);
        QMessageBox::warning(this, "error",message);
        return;
    }

    Polinoms polinom;
    make_polinom(polinom,t);
    Polinoms *z = new Polinoms(polinom);
    listmain.insert_end(z);
    string ans = "";
    print(polinom.last,ans,polinom.size);
    //reverse(ans.begin(),ans.end());
    text = QString::fromStdString(ans);
    QStandardItem *item = new QStandardItem();
    QStandardItemModel *model = qobject_cast<QStandardItemModel*>(ui->listView->model());
    int row = model->rowCount();
    model->appendRow(item);


    QPushButton *button = new QPushButton(text);
    button->setStyleSheet("text-align: left;");
    button->setProperty("rowIndex", row);


    connect(button, &QPushButton::clicked, [this, row]() {
        onListItemClicked(row);
    });

    ui->listView->setIndexWidget(item->index(), button);
    ui->lineEdit->clear();
}




void MainWindow::on_pushButton_2_clicked()
{
    if(colored.size()<2){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>2){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head, *b =listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        if(x==-1) x = t;
        else y = t;
    }

    while(x || y){
        if(x!=0){
            a = a->next;
            x--;
        }
        if(y!=0){
            b = b->next;
            y--;
        }
    }

    Polinoms c = (*a) + (*b);
    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());

    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);

}


void MainWindow::on_pushButton_3_clicked()
{
    if(colored.size()<2){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>2){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head, *b =listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        if(x==-1) x = t;
        else y = t;
    }

    while(x || y){
        if(x!=0){
            a = a->next;
            x--;
        }
        if(y!=0){
            b = b->next;
            y--;
        }
    }

    Polinoms c = (*a) - (*b);
    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());
    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_4_clicked()
{
    if(colored.size()<2){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>2){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head, *b =listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        if(x==-1) x = t;
        else y = t;
    }

    while(x || y){
        if(x!=0){
            a = a->next;
            x--;
        }
        if(y!=0){
            b = b->next;
            y--;
        }
    }

    Polinoms c = (*a) * (*b);
    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());
    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_5_clicked()
{
    if(colored.size()<2){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>2){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head, *b =listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        if(x==-1) x = t;
        else y = t;
    }

    while(x || y){
        if(x!=0){
            a = a->next;
            x--;
        }
        if(y!=0){
            b = b->next;
            y--;
        }
    }

    if(b->size==1 && b->head->cof ==0){
        QMessageBox::warning(this, "error","деление на 0");
        return;
    }


    try {
        (*a) / (*b);
    } catch (const Error &a) {
        QString message = QString::fromStdString(a.er);
        QMessageBox::warning(this, "error",message);
        return;
    }

    pair<Polinoms,Polinoms> d = (*a) / (*b);
    Polinoms c = d.first;
    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());
    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_11_clicked()
{
    if(colored.size()<2){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>2){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head, *b =listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        if(x==-1) x = t;
        else y = t;
    }

    while(x || y){
        if(x!=0){
            a = a->next;
            x--;
        }
        if(y!=0){
            b = b->next;
            y--;
        }
    }

    if(b->size==1 && b->head->cof ==0){
        QMessageBox::warning(this, "error","деление на 0");
        return;
    }
    try {
        (*a) / (*b);
    } catch (const Error &a) {
        QString message = QString::fromStdString(a.er);
        QMessageBox::warning(this, "error",message);
        return;
    }
    pair<Polinoms,Polinoms> d = (*a) / (*b);
    Polinoms c = d.second;
    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());
    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_6_clicked()
{
    if(colored.size()<1){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>1){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        x = t;
    }

    while(x){
        if(x!=0){
            a = a->next;
            x--;
        }
    }
    vector<ll> roots;
    try{
        roots = whole_roots(*a);
    }
    catch (const Error &a){
        QString message = QString::fromStdString(a.er);
        QMessageBox::warning(this, "error",message);
        return;
    }
    roots =whole_roots(*a);
    string ans ="";
    for(auto t:roots){
        ans+=to_string(t) +" ";
    }
    QString text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_8_clicked()
{
    if(colored.size()<1){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>1){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        x = t;
    }

    while(x){
        if(x!=0){
            a = a->next;
            x--;
        }
    }
    vector<ll> numbers(26);
    QString text = ui->lineEdit_2->text();
    string t = text.toStdString();
    istringstream iss(t);
    string num_t;
    ll i =0;
    dl num = 0;
    while (iss >> num_t) {
        if(i>= a->cur_lett.size()){
            QMessageBox::warning(this, "error","слишком много данных");
            return;
        }
        try {
            stod(num_t);
        } catch (...) {
            QMessageBox::warning(this, "error","неверные данные");
            return;
        }
        num = stod(num_t);
        numbers[a->cur_lett[i]] = num;
        ++i;
    }

    ll ans = dote(numbers,*a);
    text = QString::number(ans);
    ui->lineEdit->setText(text);
}

void MainWindow::on_pushButton_7_clicked()
{
    if(colored.size()<1){
        QMessageBox::warning(this, "error","выбрано недосточно многочленов");
        return;
    }
    if(colored.size()>1){
        QMessageBox::warning(this, "error","выбрано слишком много многочленов");
        return;
    }

    Polinoms *a = listmain.head;
    ll x =-1,y=-1;
    for(auto t:colored){
        x = t;
    }

    while(x){
        if(x!=0){
            a = a->next;
            x--;
        }
    }

    QString text = ui->lineEdit_3->text();
    string t = text.toStdString();

    istringstream iss(t);
    string num_t;
    ll in = -1,n = -1, i = 0;
    char per;
    while (iss >> num_t) {
        if(i>= 2){
            QMessageBox::warning(this, "error","слишком много данных");
            return;
        }
        try {
            if(n==-1){
                stoll(num_t);
            }
        } catch (...) {
            QMessageBox::warning(this, "error","неверные данные");
            return;
        }
        if(n==-1){
            n = stoll(num_t);
        }
        else{
            if(num_t.size()>1 || !isalpha(num_t[0])){
                QMessageBox::warning(this, "error","неверные данные");
                return;
            }
            per = num_t[0];
            in = per-'a';
        }
        ++i;
    }
    if(i!=2){
        QMessageBox::warning(this, "error","слишком мало данных");
        return;
    }
    Polinoms c = n_proizv(*a,n,in);

    string ans = "";
    print(c.last,ans,c.size);
    if(ans.empty()) ans = "0";
    //reverse(ans.begin(),ans.end());
    text = QString::fromStdString(ans);


    ui->lineEdit->setText(text);
}


void MainWindow::on_pushButton_12_clicked()
{

    QString text = ui->lineEdit_4->text();


    bool f;
    int in = text.toInt(&f);
    in--;
    if (!f || in < 0) {
        QMessageBox::warning(this, "Ошибка", "Введите корректный номер элемента");
        return;
    }


    QStandardItemModel *model = qobject_cast<QStandardItemModel*>(ui->listView->model());


    if (in >= model->rowCount()) {
        QMessageBox::warning(this, "Ошибка", "Элемента с таким номером не существует");
        return;
    }

    Polinoms *a = listmain.head;
    ll x = in;

    while(x){
        if(x!=0){
            a = a->next;
            x--;
        }
    }
    listmain.delet(a);
    if(std::find(colored.begin(),colored.end(),in)!=colored.end()){
        colored.erase(std::find(colored.begin(),colored.end(),in));
    }
    vector<ll> tmp;
    if(!colored.empty()){
        for (auto y : colored) {
            if (y > in) {
                tmp.push_back(y - 1);
            } else  {
                tmp.push_back(y);
            }
        }
        colored = tmp;
    }


    model->removeRow(in);


    for (int i = in; i < model->rowCount(); ++i) {
        QStandardItem *item = model->item(i);
        if (item) {
            QPushButton *button = qobject_cast<QPushButton*>(ui->listView->indexWidget(item->index()));
            if (button) {
                button->setProperty("rowIndex", i);
                button->disconnect();
                connect(button, &QPushButton::clicked, [this, i]() {
                    onListItemClicked(i);
                });
            }
        }
    }


    ui->lineEdit_4->clear();


}


void MainWindow::on_pushButton_9_clicked()
{
    QString name = QFileDialog::getSaveFileName(this,tr("Сохранить многочлены в файл"),QDir::homePath(),tr("Текстовые файлы (*.txt);;Все файлы (*)"));
    if (name.isEmpty()) {
        return;
    }

    QFile file(name);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать файл: " + file.errorString());
        return;
    }

    QTextStream out(&file);
    QStandardItemModel *model = qobject_cast<QStandardItemModel*>(ui->listView->model());
    int savedCount = 0;
    for (int i = 0; i < model->rowCount(); ++i) {
        QStandardItem *item = model->item(i);
        if (item) {
            QPushButton *button = qobject_cast<QPushButton*>(ui->listView->indexWidget(item->index()));
            if (button) {
                QString text = button->text();
                out << text << "\n";
                savedCount++;
            }
        }
    }

    file.close();
}

void MainWindow::on_pushButton_10_clicked()
{

    QString name = QFileDialog::getOpenFileName(this, tr("Открыть файл с многочленами"),QDir::homePath(),   tr("Текстовые файлы (*.txt);;Все файлы (*)"));


    if (name.isEmpty()) {
        return;
    }

    QFile file(name);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл: " + file.errorString());
        return;
    }

    QTextStream in(&file);
    QStandardItemModel *model = qobject_cast<QStandardItemModel*>(ui->listView->model());

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (line.isEmpty()) {
            continue;
        }

        string t = line.toStdString();

        try {
            s0(t);
            Polinoms polinom;
            make_polinom(polinom, t);
            Polinoms *z = new Polinoms(polinom);
            listmain.insert_end(z);

            string ans = "";
            print(polinom.last, ans, polinom.size);
            QString text = QString::fromStdString(ans);

            QStandardItem *item = new QStandardItem();
            int row = model->rowCount();
            model->appendRow(item);

            QPushButton *button = new QPushButton(text);
            button->setStyleSheet("text-align: left;");
            button->setProperty("rowIndex", row);

            connect(button, &QPushButton::clicked, [this, row]() {
                onListItemClicked(row);
            });

            ui->listView->setIndexWidget(item->index(), button);

        } catch (const Error &a) {
            continue;
        }
    }

    file.close();
}
