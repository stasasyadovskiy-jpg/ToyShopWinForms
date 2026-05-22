// Forms/RegisterForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include "UserManager.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class RegisterForm : public Form {
    private:
        UserManager* userManager;
        bool isAdmin;

        TextBox^ txtLastName;
        TextBox^ txtFirstName;
        TextBox^ txtLogin;
        TextBox^ txtPassword;
        TextBox^ txtConfirmPass;

        void InitializeComponent() {
            this->Text = isAdmin ? L"Регистрация администратора" : L"Регистрация покупателя";
            this->Size = Drawing::Size(380, 350);
            this->StartPosition = FormStartPosition::CenterParent;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->BackColor = Color::White;

            // Поля ввода
            txtLastName = gcnew TextBox();
            txtLastName->Location = Drawing::Point(130, 30);
            txtLastName->Size = Drawing::Size(200, 23);

            txtFirstName = gcnew TextBox();
            txtFirstName->Location = Drawing::Point(130, 70);
            txtFirstName->Size = Drawing::Size(200, 23);

            txtLogin = gcnew TextBox();
            txtLogin->Location = Drawing::Point(130, 110);
            txtLogin->Size = Drawing::Size(200, 23);

            txtPassword = gcnew TextBox();
            txtPassword->Location = Drawing::Point(130, 150);
            txtPassword->Size = Drawing::Size(200, 23);
            txtPassword->PasswordChar = '*';

            txtConfirmPass = gcnew TextBox();
            txtConfirmPass->Location = Drawing::Point(130, 190);
            txtConfirmPass->Size = Drawing::Size(200, 23);
            txtConfirmPass->PasswordChar = '*';

            // Подписи
            Label^ lblLastName = gcnew Label();
            lblLastName->Text = L"Фамилия:";
            lblLastName->Location = Drawing::Point(20, 33);
            lblLastName->Size = Drawing::Size(100, 23);

            Label^ lblFirstName = gcnew Label();
            lblFirstName->Text = L"Имя:";
            lblFirstName->Location = Drawing::Point(20, 73);
            lblFirstName->Size = Drawing::Size(100, 23);

            Label^ lblLogin = gcnew Label();
            lblLogin->Text = L"Логин:";
            lblLogin->Location = Drawing::Point(20, 113);
            lblLogin->Size = Drawing::Size(100, 23);

            Label^ lblPassword = gcnew Label();
            lblPassword->Text = L"Пароль:";
            lblPassword->Location = Drawing::Point(20, 153);
            lblPassword->Size = Drawing::Size(100, 23);

            Label^ lblConfirm = gcnew Label();
            lblConfirm->Text = L"Подтвердите:";
            lblConfirm->Location = Drawing::Point(20, 193);
            lblConfirm->Size = Drawing::Size(100, 23);

            // Кнопки
            Button^ btnOk = gcnew Button();
            btnOk->Text = L"ЗАРЕГИСТРИРОВАТЬ";
            btnOk->BackColor = Color::LightGreen;
            btnOk->Size = Drawing::Size(140, 35);
            btnOk->Location = Drawing::Point(40, 240);
            btnOk->Click += gcnew EventHandler(this, &RegisterForm::OnRegister);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"ОТМЕНА";
            btnCancel->Size = Drawing::Size(140, 35);
            btnCancel->Location = Drawing::Point(190, 240);
            btnCancel->Click += gcnew EventHandler(this, &RegisterForm::OnCancel);

            // Добавляем элементы
            this->Controls->Add(txtLastName);
            this->Controls->Add(txtFirstName);
            this->Controls->Add(txtLogin);
            this->Controls->Add(txtPassword);
            this->Controls->Add(txtConfirmPass);
            this->Controls->Add(lblLastName);
            this->Controls->Add(lblFirstName);
            this->Controls->Add(lblLogin);
            this->Controls->Add(lblPassword);
            this->Controls->Add(lblConfirm);
            this->Controls->Add(btnOk);
            this->Controls->Add(btnCancel);
        }

    public:
        RegisterForm(UserManager* um, bool admin) {
            userManager = um;
            isAdmin = admin;
            InitializeComponent();
        }

    private:
        void OnRegister(Object^ sender, EventArgs^ e) {
            if (txtPassword->Text != txtConfirmPass->Text) {
                MessageBox::Show(L"Пароли не совпадают!", L"Ошибка");
                return;
            }

            if (txtPassword->Text->Length < 3) {
                MessageBox::Show(L"Пароль должен быть минимум 3 символа!", L"Ошибка");
                return;
            }

            using namespace msclr::interop;

            std::string lastName = marshal_as<std::string>(txtLastName->Text);
            std::string firstName = marshal_as<std::string>(txtFirstName->Text);
            std::string login = marshal_as<std::string>(txtLogin->Text);
            std::string password = marshal_as<std::string>(txtPassword->Text);
            std::string role = isAdmin ? "admin" : "buyer";

            if (userManager->registerUser(lastName, firstName, login, password, role)) {
                MessageBox::Show(L"Регистрация успешно завершена!", L"Успех");
                this->Close();
            }
            else {
                MessageBox::Show(L"Ошибка! Логин уже существует.", L"Ошибка");
            }
        }

        void OnCancel(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };
}