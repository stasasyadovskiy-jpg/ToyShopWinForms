// Forms/AdminDialog.h
#pragma once
#include "Warehouse.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class EditPriceDialog : public Form {
    private:
        Warehouse* warehouse;
        int toyId;
        TextBox^ txtNewPrice;

    public:
        EditPriceDialog(Warehouse* w, int id, String^ currentPrice) {
            warehouse = w;
            toyId = id;

            this->Text = L"Изменение цены";
            this->Size = Drawing::Size(300, 150);
            this->StartPosition = FormStartPosition::CenterParent;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            Label^ lblPrice = gcnew Label();
            lblPrice->Text = L"Новая цена:";
            lblPrice->Location = Drawing::Point(20, 25);
            lblPrice->Size = Drawing::Size(100, 25);

            txtNewPrice = gcnew TextBox();
            txtNewPrice->Text = currentPrice;
            txtNewPrice->Location = Drawing::Point(120, 23);
            txtNewPrice->Size = Drawing::Size(130, 25);

            Button^ btnOk = gcnew Button();
            btnOk->Text = L"СОХРАНИТЬ";
            btnOk->BackColor = Color::LightGreen;
            btnOk->Size = Drawing::Size(100, 35);
            btnOk->Location = Drawing::Point(30, 70);
            btnOk->Click += gcnew EventHandler(this, &EditPriceDialog::OnSave);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"ОТМЕНА";
            btnCancel->Size = Drawing::Size(100, 35);
            btnCancel->Location = Drawing::Point(150, 70);
            btnCancel->Click += gcnew EventHandler(this, &EditPriceDialog::OnCancel);

            this->Controls->Add(lblPrice);
            this->Controls->Add(txtNewPrice);
            this->Controls->Add(btnOk);
            this->Controls->Add(btnCancel);
        }

    private:
        void OnSave(Object^ sender, EventArgs^ e) {
            double newPrice = Convert::ToDouble(txtNewPrice->Text);
            if (warehouse->updatePrice(toyId, newPrice)) {
                MessageBox::Show(L"Цена обновлена!", L"Успех");
                this->Close();
            }
        }

        void OnCancel(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };

    public ref class EditQuantityDialog : public Form {
    private:
        Warehouse* warehouse;
        int toyId;
        TextBox^ txtDelta;

    public:
        EditQuantityDialog(Warehouse* w, int id) {
            warehouse = w;
            toyId = id;

            this->Text = L"Изменение количества";
            this->Size = Drawing::Size(350, 150);
            this->StartPosition = FormStartPosition::CenterParent;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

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
            btnOk->Size = Drawing::Size(100, 35);
            btnOk->Location = Drawing::Point(30, 70);
            btnOk->Click += gcnew EventHandler(this, &EditQuantityDialog::OnSave);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"ОТМЕНА";
            btnCancel->Size = Drawing::Size(100, 35);
            btnCancel->Location = Drawing::Point(150, 70);
            btnCancel->Click += gcnew EventHandler(this, &EditQuantityDialog::OnCancel);

            this->Controls->Add(lblDelta);
            this->Controls->Add(txtDelta);
            this->Controls->Add(btnOk);
            this->Controls->Add(btnCancel);
        }

    private:
        void OnSave(Object^ sender, EventArgs^ e) {
            int delta = Convert::ToInt32(txtDelta->Text);
            if (warehouse->updateQuantity(toyId, delta)) {
                MessageBox::Show(L"Количество обновлено!", L"Успех");
                this->Close();
            }
            else {
                MessageBox::Show(L"Ошибка! Недостаточно товара.", L"Ошибка");
            }
        }

        void OnCancel(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };
}