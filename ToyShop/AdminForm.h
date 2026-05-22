// Forms/AdminForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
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
        Button^ btnRefresh;
        Button^ btnLogout;

        void InitializeComponent() {
            this->Text = L"ToyShop - Панель администратора";
            this->Size = Drawing::Size(950, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            // Заголовок
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"УПРАВЛЕНИЕ СКЛАДОМ";
            lblTitle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, FontStyle::Bold);
            lblTitle->ForeColor = Color::DarkBlue;
            lblTitle->Size = Drawing::Size(900, 40);
            lblTitle->Location = Drawing::Point(20, 10);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            // Таблица товаров
            dgvToys = gcnew DataGridView();
            dgvToys->Location = Drawing::Point(20, 60);
            dgvToys->Size = Drawing::Size(900, 420);
            dgvToys->ReadOnly = true;
            dgvToys->AllowUserToAddRows = false;
            dgvToys->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvToys->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvToys->BackgroundColor = Color::White;

            // Информационная панель
            lblInfo = gcnew Label();
            lblInfo->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            lblInfo->ForeColor = Color::DarkBlue;
            lblInfo->Size = Drawing::Size(500, 35);
            lblInfo->Location = Drawing::Point(20, 490);
            lblInfo->TextAlign = ContentAlignment::MiddleLeft;

            // Кнопка обновления
            btnRefresh = gcnew Button();
            btnRefresh->Text = L"ОБНОВИТЬ";
            btnRefresh->BackColor = Color::LightBlue;
            btnRefresh->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnRefresh->Size = Drawing::Size(120, 40);
            btnRefresh->Location = Drawing::Point(550, 490);
            btnRefresh->FlatStyle = FlatStyle::Flat;
            btnRefresh->Click += gcnew EventHandler(this, &AdminForm::OnRefresh);

            // Кнопка выхода
            btnLogout = gcnew Button();
            btnLogout->Text = L"ВЫХОД";
            btnLogout->BackColor = Color::LightCoral;
            btnLogout->ForeColor = Color::White;
            btnLogout->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnLogout->Size = Drawing::Size(120, 40);
            btnLogout->Location = Drawing::Point(800, 490);
            btnLogout->FlatStyle = FlatStyle::Flat;
            btnLogout->Click += gcnew EventHandler(this, &AdminForm::OnLogout);

            // Добавляем элементы
            this->Controls->Add(lblTitle);
            this->Controls->Add(dgvToys);
            this->Controls->Add(lblInfo);
            this->Controls->Add(btnRefresh);
            this->Controls->Add(btnLogout);

            LoadToys();
        }

    public:
        AdminForm(User* user, Warehouse* w) {
            currentUser = user;
            warehouse = w;
            InitializeComponent();

            System::String^ adminName = gcnew String(currentUser->getFullName().c_str());
            lblInfo->Text = L"Администратор: " + adminName;
        }

        void LoadToys() {
            dgvToys->Rows->Clear();
            dgvToys->Columns->Clear();

            // Настройка колонок
            dgvToys->Columns->Add(L"ID", L"ID");
            dgvToys->Columns->Add(L"Name", L"Название");
            dgvToys->Columns->Add(L"Category", L"Категория");
            dgvToys->Columns->Add(L"Price", L"Цена (руб.)");
            dgvToys->Columns->Add(L"Stock", L"Количество");

            // Загружаем данные
            auto toys = warehouse->getAllToys();
            for (const auto& toy : toys) {
                dgvToys->Rows->Add(
                    gcnew String(std::to_string(toy.getId()).c_str()),
                    gcnew String(toy.getName().c_str()),
                    gcnew String(toy.getCategory().c_str()),
                    gcnew String(std::to_string(toy.getPrice()).c_str()),
                    gcnew String(std::to_string(toy.getQuantity()).c_str())
                );
            }
        }

        void OnRefresh(Object^ sender, EventArgs^ e) {
            LoadToys();
            MessageBox::Show(L"Список товаров обновлён!", L"Обновление",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        void OnLogout(Object^ sender, EventArgs^ e) {
            warehouse->saveToys();
            this->Close();
        }
    };
}