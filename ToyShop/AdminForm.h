// Forms/AdminForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include <iomanip>
#include <sstream>
#include "Warehouse.h"
#include "User.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class AdminForm : public Form {
    private:
        User* currentUser;
        Warehouse* warehouse;
        DataGridView^ dgvToys;
        Label^ lblInfo;
        Button^ btnLogout;
        Button^ btnAddToy;
        Button^ btnDeleteToy;
        Button^ btnEditPrice;
        Button^ btnEditQuantity;
        Button^ btnRefresh;

        TextBox^ txtName;
        TextBox^ txtCategory;
        TextBox^ txtPrice;
        TextBox^ txtQuantity;

        Form^ priceDialog;
        TextBox^ txtNewPrice;
        int editingToyId;

        Form^ qtyDialog;
        TextBox^ txtDelta;

        String^ FormatPrice(double price) {
            std::stringstream ss;
            ss << std::fixed << std::setprecision(2) << price;
            return gcnew String(ss.str().c_str());
        }

        void InitializeComponent() {
            this->Text = L"ToyShop - Панель администратора";
            this->Size = Drawing::Size(1000, 700);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"УПРАВЛЕНИЕ СКЛАДОМ";
            lblTitle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::DarkBlue;
            lblTitle->Size = Drawing::Size(900, 40);
            lblTitle->Location = Drawing::Point(20, 10);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            // Таблица товаров
            dgvToys = gcnew DataGridView();
            dgvToys->Location = Drawing::Point(20, 60);
            dgvToys->Size = Drawing::Size(940, 300);
            dgvToys->ReadOnly = true;
            dgvToys->AllowUserToAddRows = false;
            dgvToys->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvToys->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvToys->BackgroundColor = Color::White;
            dgvToys->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvToys->RowHeadersVisible = false;
            dgvToys->AllowUserToResizeColumns = false;
            dgvToys->AllowUserToResizeRows = false;
            dgvToys->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            dgvToys->ColumnHeadersHeight = 35;
            
            // Убираем выделение - важные настройки
            dgvToys->ClearSelection();
            dgvToys->CurrentCell = nullptr;
            
            // Включаем вертикальные линии между столбцами
            dgvToys->CellBorderStyle = DataGridViewCellBorderStyle::Single;
            dgvToys->GridColor = Color::LightGray;

            // Настройка заголовков
            dgvToys->EnableHeadersVisualStyles = false;
            dgvToys->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(240, 240, 240);
            dgvToys->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            dgvToys->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
            dgvToys->ColumnHeadersDefaultCellStyle->ForeColor = Color::DarkBlue;

            // Настройка ячеек
            dgvToys->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvToys->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
            dgvToys->RowTemplate->Height = 30;
            dgvToys->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(248, 248, 248);
            
            // Отключаем выделение при загрузке
            dgvToys->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            // Подписываемся на событие загрузки формы, чтобы сбросить выделение
            this->Shown += gcnew EventHandler(this, &AdminForm::OnFormShown);

            // Группа добавления товара
            GroupBox^ groupAdd = gcnew GroupBox();
            groupAdd->Text = L"ДОБАВИТЬ ТОВАР";
            groupAdd->Size = Drawing::Size(480, 180);
            groupAdd->Location = Drawing::Point(20, 380);
            groupAdd->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);

            Label^ lblName = gcnew Label();
            lblName->Text = L"Название:";
            lblName->Location = Drawing::Point(15, 35);
            lblName->Size = Drawing::Size(90, 25);
            lblName->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            txtName = gcnew TextBox();
            txtName->Location = Drawing::Point(120, 33);
            txtName->Size = Drawing::Size(330, 25);

            Label^ lblCategory = gcnew Label();
            lblCategory->Text = L"Категория:";
            lblCategory->Location = Drawing::Point(15, 75);
            lblCategory->Size = Drawing::Size(90, 25);
            lblCategory->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            txtCategory = gcnew TextBox();
            txtCategory->Location = Drawing::Point(120, 73);
            txtCategory->Size = Drawing::Size(330, 25);

            Label^ lblPriceAdd = gcnew Label();
            lblPriceAdd->Text = L"Цена:";
            lblPriceAdd->Location = Drawing::Point(15, 115);
            lblPriceAdd->Size = Drawing::Size(90, 25);
            lblPriceAdd->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            txtPrice = gcnew TextBox();
            txtPrice->Location = Drawing::Point(120, 113);
            txtPrice->Size = Drawing::Size(120, 25);

            Label^ lblQtyAdd = gcnew Label();
            lblQtyAdd->Text = L"Количество:";
            lblQtyAdd->Location = Drawing::Point(260, 115);
            lblQtyAdd->Size = Drawing::Size(90, 25);
            lblQtyAdd->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            txtQuantity = gcnew TextBox();
            txtQuantity->Location = Drawing::Point(360, 113);
            txtQuantity->Size = Drawing::Size(90, 25);

            btnAddToy = gcnew Button();
            btnAddToy->Text = L"ДОБАВИТЬ";
            btnAddToy->BackColor = Color::LightGreen;
            btnAddToy->Size = Drawing::Size(120, 35);
            btnAddToy->Location = Drawing::Point(180, 140);
            btnAddToy->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnAddToy->Click += gcnew EventHandler(this, &AdminForm::OnAddToy);

            groupAdd->Controls->Add(lblName);
            groupAdd->Controls->Add(txtName);
            groupAdd->Controls->Add(lblCategory);
            groupAdd->Controls->Add(txtCategory);
            groupAdd->Controls->Add(lblPriceAdd);
            groupAdd->Controls->Add(txtPrice);
            groupAdd->Controls->Add(lblQtyAdd);
            groupAdd->Controls->Add(txtQuantity);
            groupAdd->Controls->Add(btnAddToy);

            // Группа редактирования
            GroupBox^ groupEdit = gcnew GroupBox();
            groupEdit->Text = L"РЕДАКТИРОВАТЬ/УДАЛИТЬ";
            groupEdit->Size = Drawing::Size(455, 180);
            groupEdit->Location = Drawing::Point(505, 380);
            groupEdit->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);

            btnDeleteToy = gcnew Button();
            btnDeleteToy->Text = L"УДАЛИТЬ ВЫБРАННЫЙ";
            btnDeleteToy->BackColor = Color::LightCoral;
            btnDeleteToy->Size = Drawing::Size(200, 40);
            btnDeleteToy->Location = Drawing::Point(250, 105);
            btnDeleteToy->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnDeleteToy->Click += gcnew EventHandler(this, &AdminForm::OnDeleteToy);

            btnEditPrice = gcnew Button();
            btnEditPrice->Text = L"ИЗМЕНИТЬ ЦЕНУ";
            btnEditPrice->BackColor = Color::LightBlue;
            btnEditPrice->Size = Drawing::Size(200, 35);
            btnEditPrice->Location = Drawing::Point(250, 50);
            btnEditPrice->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnEditPrice->Click += gcnew EventHandler(this, &AdminForm::OnEditPrice);

            btnEditQuantity = gcnew Button();
            btnEditQuantity->Text = L"ИЗМЕНИТЬ КОЛИЧЕСТВО";
            btnEditQuantity->BackColor = Color::LightBlue;
            btnEditQuantity->Size = Drawing::Size(200, 35);
            btnEditQuantity->Location = Drawing::Point(20, 105);
            btnEditQuantity->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, FontStyle::Bold);
            btnEditQuantity->Click += gcnew EventHandler(this, &AdminForm::OnEditQuantity);

            btnRefresh = gcnew Button();
            btnRefresh->Text = L"ОБНОВИТЬ";
            btnRefresh->BackColor = Color::LightBlue;
            btnRefresh->Size = Drawing::Size(200, 35);
            btnRefresh->Location = Drawing::Point(20, 50);
            btnRefresh->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnRefresh->Click += gcnew EventHandler(this, &AdminForm::OnRefresh);

            groupEdit->Controls->Add(btnDeleteToy);
            groupEdit->Controls->Add(btnEditPrice);
            groupEdit->Controls->Add(btnEditQuantity);
            groupEdit->Controls->Add(btnRefresh);

            // Информация об администраторе
            lblInfo = gcnew Label();
            lblInfo->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            lblInfo->ForeColor = Color::DarkBlue;
            lblInfo->Size = Drawing::Size(600, 35);
            lblInfo->Location = Drawing::Point(20, 610);
            lblInfo->TextAlign = ContentAlignment::MiddleLeft;

            // Кнопка выхода
            btnLogout = gcnew Button();
            btnLogout->Text = L"ВЫХОД";
            btnLogout->BackColor = Color::LightCoral;
            btnLogout->Size = Drawing::Size(120, 35);
            btnLogout->Location = Drawing::Point(800, 610);
            btnLogout->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnLogout->Click += gcnew EventHandler(this, &AdminForm::OnLogout);

            this->Controls->Add(lblTitle);
            this->Controls->Add(dgvToys);
            this->Controls->Add(groupAdd);
            this->Controls->Add(groupEdit);
            this->Controls->Add(lblInfo);
            this->Controls->Add(btnLogout);

            priceDialog = nullptr;
            qtyDialog = nullptr;
            txtNewPrice = nullptr;
            txtDelta = nullptr;
            editingToyId = -1;

            LoadToys();
            lblInfo->Text = L"Администратор: " + gcnew String(currentUser->getLogin().c_str());
        }

    public:
        AdminForm(User* user, Warehouse* w) {
            currentUser = user;
            warehouse = w;
            InitializeComponent();
            this->Text += L": " + gcnew String(currentUser->getLogin().c_str());
        }

        void LoadToys() {
            dgvToys->Rows->Clear();
            dgvToys->Columns->Clear();

            // Добавление колонок
            dgvToys->Columns->Add(L"ID", L"ID");
            dgvToys->Columns->Add(L"Name", L"Название");
            dgvToys->Columns->Add(L"Category", L"Категория");
            dgvToys->Columns->Add(L"Price", L"Цена (руб.)");
            dgvToys->Columns->Add(L"Stock", L"Количество");

            // Настройка выравнивания заголовков
            for (int i = 0; i < dgvToys->Columns->Count; i++) {
                dgvToys->Columns[i]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
            }

            // Настройка выравнивания ячеек
            dgvToys->Columns[0]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // ID по центру
            dgvToys->Columns[3]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;   // Цена по правому краю
            dgvToys->Columns[4]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // Количество по центру

            auto toys = warehouse->getAllToys();
            for (const auto& toy : toys) {
                dgvToys->Rows->Add(
                    gcnew String(std::to_string(toy.getId()).c_str()),
                    gcnew String(toy.getName().c_str()),
                    gcnew String(toy.getCategory().c_str()),
                    FormatPrice(toy.getPrice()),
                    gcnew String(std::to_string(toy.getQuantity()).c_str())
                );
            }
            
            // Полностью убираем выделение
            dgvToys->ClearSelection();
            dgvToys->CurrentCell = nullptr;
        }
        
        // Событие при показе формы - убираем выделение
        void OnFormShown(Object^ sender, EventArgs^ e) {
            dgvToys->ClearSelection();
            dgvToys->CurrentCell = nullptr;
        }

        void OnAddToy(Object^ sender, EventArgs^ e) {
            using namespace msclr::interop;

            if (txtName->Text->Length == 0 || txtCategory->Text->Length == 0) {
                MessageBox::Show(L"Заполните название и категорию!", L"Ошибка");
                return;
            }

            try {
                std::string name = marshal_as<std::string>(txtName->Text);
                std::string category = marshal_as<std::string>(txtCategory->Text);
                double price = Convert::ToDouble(txtPrice->Text);
                int quantity = Convert::ToInt32(txtQuantity->Text);

                if (warehouse->addToy(name, category, price, quantity)) {
                    MessageBox::Show(L"Товар добавлен!", L"Успех");
                    txtName->Clear(); txtCategory->Clear(); txtPrice->Clear(); txtQuantity->Clear();
                    LoadToys();
                }
            }
            catch (...) {
                MessageBox::Show(L"Ошибка ввода данных!", L"Ошибка");
            }
        }

        void OnDeleteToy(Object^ sender, EventArgs^ e) {
            if (dgvToys->SelectedRows->Count > 0) {
                int id = Convert::ToInt32(dgvToys->SelectedRows[0]->Cells[0]->Value);
                System::Windows::Forms::DialogResult result = MessageBox::Show(
                    L"Удалить товар?", L"Подтверждение",
                    MessageBoxButtons::YesNo, MessageBoxIcon::Question);
                if (result == System::Windows::Forms::DialogResult::Yes) {
                    warehouse->deleteToy(id);
                    LoadToys();
                }
            }
        }

        void OnEditPrice(Object^ sender, EventArgs^ e) {
            if (dgvToys->SelectedRows->Count == 0) {
                MessageBox::Show(L"Выберите товар!", L"Предупреждение");
                return;
            }

            editingToyId = Convert::ToInt32(dgvToys->SelectedRows[0]->Cells[0]->Value);
            String^ currentPrice = dgvToys->SelectedRows[0]->Cells[3]->Value->ToString();

            if (priceDialog == nullptr || !priceDialog->Visible) {
                CreatePriceDialog(currentPrice);
            }
            priceDialog->ShowDialog();
        }

        void CreatePriceDialog(String^ currentPrice) {
            priceDialog = gcnew Form();
            priceDialog->Text = L"Изменение цены";
            priceDialog->Size = Drawing::Size(300, 150);
            priceDialog->StartPosition = FormStartPosition::CenterParent;
            priceDialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            Label^ lblNewPrice = gcnew Label();
            lblNewPrice->Text = L"Новая цена:";
            lblNewPrice->Location = Drawing::Point(20, 25);
            lblNewPrice->Size = Drawing::Size(100, 25);

            txtNewPrice = gcnew TextBox();
            txtNewPrice->Text = currentPrice;
            txtNewPrice->Location = Drawing::Point(120, 23);
            txtNewPrice->Size = Drawing::Size(130, 25);

            Button^ btnOk = gcnew Button();
            btnOk->Text = L"СОХРАНИТЬ";
            btnOk->BackColor = Color::LightGreen;
            btnOk->Location = Drawing::Point(30, 70);
            btnOk->Size = Drawing::Size(100, 35);
            btnOk->Click += gcnew EventHandler(this, &AdminForm::OnPriceSave);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"ОТМЕНА";
            btnCancel->Location = Drawing::Point(150, 70);
            btnCancel->Size = Drawing::Size(100, 35);
            btnCancel->Click += gcnew EventHandler(this, &AdminForm::OnPriceCancel);

            priceDialog->Controls->Add(lblNewPrice);
            priceDialog->Controls->Add(txtNewPrice);
            priceDialog->Controls->Add(btnOk);
            priceDialog->Controls->Add(btnCancel);
        }

        void OnPriceSave(Object^ sender, EventArgs^ e) {
            try {
                double newPrice = Convert::ToDouble(txtNewPrice->Text);
                if (warehouse->updatePrice(editingToyId, newPrice)) {
                    MessageBox::Show(L"Цена обновлена!", L"Успех");
                    priceDialog->Close();
                    LoadToys();
                }
            }
            catch (...) {
                MessageBox::Show(L"Ошибка ввода цены!", L"Ошибка");
            }
        }

        void OnPriceCancel(Object^ sender, EventArgs^ e) {
            priceDialog->Close();
        }

        void OnEditQuantity(Object^ sender, EventArgs^ e) {
            if (dgvToys->SelectedRows->Count == 0) {
                MessageBox::Show(L"Выберите товар!", L"Предупреждение");
                return;
            }

            editingToyId = Convert::ToInt32(dgvToys->SelectedRows[0]->Cells[0]->Value);

            if (qtyDialog == nullptr || !qtyDialog->Visible) {
                CreateQuantityDialog();
            }
            qtyDialog->ShowDialog();
        }

        void CreateQuantityDialog() {
            qtyDialog = gcnew Form();
            qtyDialog->Text = L"Изменение количества";
            qtyDialog->Size = Drawing::Size(350, 150);
            qtyDialog->StartPosition = FormStartPosition::CenterParent;
            qtyDialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            Label^ lblDelta = gcnew Label();
            lblDelta->Text = L"Изменить кол-во (+ или -):";
            lblDelta->Location = Drawing::Point(20, 25);
            lblDelta->Size = Drawing::Size(180, 25);

            txtDelta = gcnew TextBox();
            txtDelta->Text = L"0";
            txtDelta->Location = Drawing::Point(210, 23);
            txtDelta->Size = Drawing::Size(100, 25);

            Button^ btnOk = gcnew Button();
            btnOk->Text = L"ПРИМЕНИТЬ";
            btnOk->BackColor = Color::LightGreen;
            btnOk->Location = Drawing::Point(30, 70);
            btnOk->Size = Drawing::Size(100, 35);
            btnOk->Click += gcnew EventHandler(this, &AdminForm::OnQuantitySave);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"ОТМЕНА";
            btnCancel->Location = Drawing::Point(150, 70);
            btnCancel->Size = Drawing::Size(100, 35);
            btnCancel->Click += gcnew EventHandler(this, &AdminForm::OnQuantityCancel);

            qtyDialog->Controls->Add(lblDelta);
            qtyDialog->Controls->Add(txtDelta);
            qtyDialog->Controls->Add(btnOk);
            qtyDialog->Controls->Add(btnCancel);
        }

        void OnQuantitySave(Object^ sender, EventArgs^ e) {
            try {
                int delta = Convert::ToInt32(txtDelta->Text);
                if (warehouse->updateQuantity(editingToyId, delta)) {
                    MessageBox::Show(L"Количество обновлено!", L"Успех");
                    qtyDialog->Close();
                    LoadToys();
                }
                else {
                    MessageBox::Show(L"Ошибка! Недостаточно товара.", L"Ошибка");
                }
            }
            catch (...) {
                MessageBox::Show(L"Ошибка ввода количества!", L"Ошибка");
            }
        }

        void OnQuantityCancel(Object^ sender, EventArgs^ e) {
            qtyDialog->Close();
        }

        void OnRefresh(Object^ sender, EventArgs^ e) {
            LoadToys();
            MessageBox::Show(L"Список товаров обновлён!", L"Обновление");
        }

        void OnLogout(Object^ sender, EventArgs^ e) {
            warehouse->saveToys();
            this->Close();
        }
    };
}