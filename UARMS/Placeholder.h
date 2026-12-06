#pragma once
// Placeholder (hint) text for TextBoxes.
//
// .NET Framework 4.7.2 has no TextBox::PlaceholderText, so this helper adds a
// grey hint label inside the box. The hint:
//   * shows only while the box is empty and does not have the cursor,
//   * disappears as soon as the user clicks or tabs into the box,
//   * comes back if the user leaves the box empty,
//   * is never the box's Text, so it is never saved, searched or parsed.
//
// Usage (in a form's constructor, after InitializeComponent()):
//     Placeholder::Set(txtCode, L"e.g. CS313");

namespace UARMS {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class Placeholder sealed
	{
	public:
		/// Attaches a grey hint to box. Call once per TextBox.
		static void Set(TextBox^ box, String^ hint)
		{
			gcnew Placeholder(box, hint); // kept alive by the event handlers it registers
		}

	private:
		TextBox^ box_;
		Label^ hint_;

		Placeholder(TextBox^ box, String^ hint) : box_(box)
		{
			hint_ = gcnew Label();
			hint_->Text = hint;
			hint_->AutoSize = false;
			hint_->Dock = DockStyle::Fill;
			hint_->Font = box->Font;
			hint_->ForeColor = SystemColors::GrayText;
			hint_->BackColor = box->BackColor;
			hint_->Padding = System::Windows::Forms::Padding(1, box->Multiline ? 1 : 0, 0, 0);
			hint_->TextAlign = box->Multiline ? ContentAlignment::TopLeft : ContentAlignment::MiddleLeft;
			hint_->Cursor = Cursors::IBeam;
			hint_->TabStop = false;
			hint_->Click += gcnew EventHandler(this, &Placeholder::OnHintClick);
			box->Controls->Add(hint_);

			box->Enter += gcnew EventHandler(this, &Placeholder::OnEnter);
			box->Leave += gcnew EventHandler(this, &Placeholder::OnLeave);
			box->TextChanged += gcnew EventHandler(this, &Placeholder::OnTextChanged);
			box->BackColorChanged += gcnew EventHandler(this, &Placeholder::OnBackColorChanged);

			hint_->Visible = String::IsNullOrEmpty(box->Text) && !box->ContainsFocus;
		}

		// Cursor goes into the box: hide the hint straight away.
		void OnEnter(Object^, EventArgs^) { hint_->Visible = false; }

		// Cursor leaves the box: show the hint again only if nothing was typed.
		void OnLeave(Object^, EventArgs^) { hint_->Visible = String::IsNullOrEmpty(box_->Text); }

		// Text set by code (loading a record, clearing the form) updates the hint too.
		void OnTextChanged(Object^, EventArgs^)
		{
			hint_->Visible = String::IsNullOrEmpty(box_->Text) && !box_->ContainsFocus;
		}

		// Clicking on the hint puts the cursor in the box (which hides the hint).
		void OnHintClick(Object^, EventArgs^) { box_->Focus(); }

		void OnBackColorChanged(Object^, EventArgs^) { hint_->BackColor = box_->BackColor; }
	};
}
