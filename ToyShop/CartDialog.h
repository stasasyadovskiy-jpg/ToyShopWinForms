// Forms/CartDialog.h
#pragma once
#include "Cart.h"
#include "User.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class CartDialog : public Form {
    private:
        Cart* cart;
        User* currentUser;
        Warehouse* warehouse;
        DataGridView^ dgvCart;
        Label^ lblTotal;
        NumericUpDown^ nudQuantity;

        void InitializeComponent() {
            this->Text = L"Моя корзина";
            this->Size = Drawing::Size(800, 550);
            this->StartPosition = FormStartPosition::CenterParent;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            dgvCart = gcnew DataGridView();
            dgvCart->Location = Drawing::Point(12, 12);
            dgvCart->Size = Drawing::Size(760, 350);
            dgvCart->ReadOnly = true;
            dgvCart->AllowUserToAddRows = false;
            dgvCart->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvCart->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            lblTotal = gcnew Label();
            lblTotal->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, FontStyle::Bold);
            lblTotal->ForeColor = Color::DarkRed;
            lblTotal->Size = Drawing::Size(300, 30);
            lblTotal->Location = Drawing::Point(12, 370);

            Label^ lblNewQty = gcnew Label();
            lblNewQty->Text = L"Новое количество:";
            lblNewQty->Location = Drawing::Point(12, 420);
            lblNewQty->Size = Drawing::Size(120, 25);

            nudQuantity = gcnew NumericUpDown();
            nudQuantity->Minimum = 1;
            nudQuantity->Location = Drawing::Point(140, 418);
            nudQuantity->Size = Drawing::Size(60, 25);

            Button^ btnRemove = gcnew Button();
            btnRemove->Text = L"УДАЛИТЬ";
            btnRemove->BackColor = Color::LightCoral;
            btnRemove->Size = Drawing::Size(100, 35);
            btnRemove->Location = Drawing::Point(220, 415);
            btnRemove->Click += gcnew EventHandler(this, &CartDialog::OnRemove);

            Button^ btnUpdate = gcnew Button();
            btnUpdate->Text = L"ИЗМЕНИТЬ";
            btnUpdate->Size = Drawing::Size(100, 35);
            btnUpdate->Location = Drawing::Point(330, 415);
            btnUpdate->Click += gcnew EventHandler(this, &CartDialog::OnUpdate);

            Button^ btnCheckout = gcnew Button();
            btnCheckout->Text = L"ОФОРМИТЬ ЗАКАЗ";
            btnCheckout->BackColor = Color::LightGreen;
            btnCheckout->Size = Drawing::Size(150, 40);
            btnCheckout->Location = Drawing::Point(480, 415);
            btnCheckout->Click += gcnew EventHandler(this, &CartDialog::OnCheckout);

            Button^ btnClose = gcnew Button();
            btnClose->Text = L"ЗАКРЫТЬ";
            btnClose->Size = Drawing::Size(100, 35);
            btnClose->Location = Drawing::Point(670, 415);
            btnClose->Click += gcnew EventHandler(this, &CartDialog::OnClose);

            this->Controls->Add(dgvCart);
            this->Controls->Add(lblTotal);
            this->Controls->Add(lblNewQty);
            this->Controls->Add(nudQuantity);
            this->Controls->Add(btnRemove);
            this->Controls->Add(btnUpdate);
            this->Controls->Add(btnCheckout);
            this->Controls->Add(btnClose);

            RefreshCart();
        }

    public:
        CartDialog(Cart* c, User* user, Warehouse* w) {
            cart = c;
            currentUser = user;
            warehouse = w;
            InitializeComponent();
        }

        void RefreshCart() {
            dgvCart->Rows->Clear();
            dgvCart->Columns->Clear();

            dgvCart->Columns->Add(L"ID", L"ID");
            dgvCart->Columns->Add(L"Name", L"Название");
            dgvCart->Columns->Add(L"Price", L"Цена");
            dgvCart->Columns->Add(L"Quantity", L"Количество");
            dgvCart->Columns->Add(L"Total", L"Сумма");

            double total = 0;
            for (const auto& item : cart->getItems()) {
                double sum = item.price * item.quantity;
                total += sum;
                dgvCart->Rows->Add(
                    gcnew String(std::to_string(item.id).c_str()),
                    gcnew String(item.name.c_str()),
                    gcnew String(std::to_string(item.price).c_str()),
                    gcnew String(std::to_string(item.quantity).c_str()),
                    gcnew String(std::to_string(sum).c_str())
                );
            }

            lblTotal->Text = L"ИТОГО: " + gcnew String(std::to_string(total).c_str()) + L" руб.";
        }

    private:
        void OnRemove(Object^ sender, EventArgs^ e) {
            if (dgvCart->SelectedRows->Count > 0) {
                int id = Convert::ToInt32(dgvCart->SelectedRows[0]->Cells[0]->Value);
                cart->removeItem(id);
                RefreshCart();
            }
        }

        void OnUpdate(Object^ sender, EventArgs^ e) {
            if (dgvCart->SelectedRows->Count > 0) {
                int id = Convert::ToInt32(dgvCart->SelectedRows[0]->Cells[0]->Value);
                int newQty = (int)nudQuantity->Value;
                if (cart->updateQuantity(id, newQty)) {
                    RefreshCart();
                }
                else {
                    MessageBox::Show(L"Недостаточно товара на складе!", L"Ошибка");
                }
            }
        }

        void OnCheckout(Object^ sender, EventArgs^ e) {
            if (!cart->isEmpty()) {
                int orderNum = cart->getNextOrderNumber();
                std::string receipt = cart->generateReceipt(*currentUser, orderNum);

                MessageBox::Show(gcnew String(receipt.c_str()),
                    L"ЧЕК №" + gcnew String(std::to_string(orderNum).c_str()),
                    MessageBoxButtons::OK, MessageBoxIcon::Information);

                cart->clear();
                this->Close();
                MessageBox::Show(L"Заказ оформлен!", L"Успех");
            }
        }

        void OnClose(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };
}