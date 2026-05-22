// Forms/BuyerForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include "Warehouse.h"
#include "User.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class BuyerForm : public Form {
    private:
        User* currentUser;
        Warehouse* warehouse;
        DataGridView^ dgvCatalog;
        Label^ lblInfo;
        Button^ btnLogout;

        void InitializeComponent() {
            this->Text = L"ToyShop - Панель покупателя";
            this->Size = Drawing::Size(950, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            // Заголовок
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"КАТАЛОГ ТОВАРОВ";
            lblTitle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, FontStyle::Bold);
            lblTitle->ForeColor = Color::DarkBlue;
            lblTitle->Size = Drawing::Size(900, 40);
            lblTitle->Location = Drawing::Point(20, 10);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            // Таблица товаров
            dgvCatalog = gcnew DataGridView();
            dgvCatalog->Location = Drawing::Point(20, 60);
            dgvCatalog->Size = Drawing::Size(900, 420);
            dgvCatalog->ReadOnly = true;
            dgvCatalog->AllowUserToAddRows = false;
            dgvCatalog->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvCatalog->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvCatalog->BackgroundColor = Color::White;

            // Информационная панель
            lblInfo = gcnew Label();
            lblInfo->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            lblInfo->ForeColor = Color::DarkGreen;
            lblInfo->Size = Drawing::Size(700, 35);
            lblInfo->Location = Drawing::Point(20, 490);
            lblInfo->TextAlign = ContentAlignment::MiddleLeft;

            // Кнопка выхода
            btnLogout = gcnew Button();
            btnLogout->Text = L"ВЫХОД";
            btnLogout->BackColor = Color::LightCoral;
            btnLogout->ForeColor = Color::White;
            btnLogout->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnLogout->Size = Drawing::Size(120, 40);
            btnLogout->Location = Drawing::Point(800, 490);
            btnLogout->FlatStyle = FlatStyle::Flat;
            btnLogout->Click += gcnew EventHandler(this, &BuyerForm::OnLogout);

            // Добавляем элементы
            this->Controls->Add(lblTitle);
            this->Controls->Add(dgvCatalog);
            this->Controls->Add(lblInfo);
            this->Controls->Add(btnLogout);

            LoadCatalog();
        }

    public:
        BuyerForm(User* user, Warehouse* w) {
            currentUser = user;
            warehouse = w;
            InitializeComponent();

            // Устанавливаем информацию о пользователе
            System::String^ userName = gcnew String(currentUser->getFullName().c_str());
            lblInfo->Text = L"Покупатель: " + userName;
        }

        void LoadCatalog() {
            dgvCatalog->Rows->Clear();
            dgvCatalog->Columns->Clear();

            // Настройка колонок
            dgvCatalog->Columns->Add(L"ID", L"ID");
            dgvCatalog->Columns->Add(L"Name", L"Название");
            dgvCatalog->Columns->Add(L"Category", L"Категория");
            dgvCatalog->Columns->Add(L"Price", L"Цена (руб.)");
            dgvCatalog->Columns->Add(L"Stock", L"На складе");

            // Загружаем данные
            auto toys = warehouse->getAllToys();
            for (const auto& toy : toys) {
                dgvCatalog->Rows->Add(
                    gcnew String(std::to_string(toy.getId()).c_str()),
                    gcnew String(toy.getName().c_str()),
                    gcnew String(toy.getCategory().c_str()),
                    gcnew String(std::to_string(toy.getPrice()).c_str()),
                    gcnew String(std::to_string(toy.getQuantity()).c_str())
                );
            }
        }

        void OnLogout(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };
}