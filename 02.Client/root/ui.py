#==============================================================
# File: root/ui.py
#==============================================================

# 1. Search inside class EditLine.__init__():
		self.bCodePage = False

		if app.ENABLE_IKASHOP_RENEWAL:
			self.updateEvent = None

# 2. Add after:
		if app.ENABLE_EDITLINE_SELECTION:
			self.isDragSelecting = False

# 3. Search inside class EditLine.OnSetFocus():
		wndMgr.ShowCursor(self.hWnd, True)

# 4. Add after:
		if app.ENABLE_EDITLINE_SELECTION:
			self.isDragSelecting = False

# 5. Search inside class EditLine.OnKillFocus():
	def OnKillFocus(self):
		self.SetText(ime.GetText(self.bCodePage))

# 6. Replace with:
	def OnKillFocus(self):
		if app.ENABLE_EDITLINE_SELECTION:
			self.isDragSelecting = False
			ime.ClearSelection()
		self.SetText(ime.GetText(self.bCodePage))

# 7. Search inside class EditLine.OnKeyDown():
		if app.DIK_LCONTROL == key:
			return False
		if app.DIK_V == key:
			if app.IsPressed(app.DIK_LCONTROL):
				ime.PasteTextFromClipBoard()

# 8. Replace with:
		if app.DIK_LCONTROL == key:
			return False
		if app.ENABLE_EDITLINE_SELECTION:
			if app.DIK_RCONTROL == key:
				return False
			if app.IsPressed(app.DIK_LCONTROL) or app.IsPressed(app.DIK_RCONTROL):
				if app.DIK_A == key:
					ime.SelectAll()
					return True
				if app.DIK_C == key and not wndMgr.IsSecret(self.hWnd):
					ime.CopySelection()
					return True
				if app.DIK_X == key and not wndMgr.IsSecret(self.hWnd):
					ime.CutSelection()
					return True
				if app.DIK_V == key:
					ime.PasteTextFromClipBoard()
					return True
		else:
			if app.DIK_V == key:
				if app.IsPressed(app.DIK_LCONTROL):
					ime.PasteTextFromClipBoard()

# 9. Search inside class EditLine.OnIMEKeyDown():
	def OnIMEKeyDown(self, key):
		# Left
		if app.VK_LEFT == key:
			ime.MoveLeft()
			return True
		# Right
		if app.VK_RIGHT == key:
			ime.MoveRight()
			return True

		# Home
		if app.VK_HOME == key:
			ime.MoveHome()
			return True
		# End
		if app.VK_END == key:
			ime.MoveEnd()
			return True

# 10. Replace with:
	def OnIMEKeyDown(self, key):
		if app.ENABLE_EDITLINE_SELECTION:
			bShift = (app.IsPressed(app.DIK_LSHIFT) or app.IsPressed(app.DIK_RSHIFT))
			# Left
			if app.VK_LEFT == key:
				ime.MoveLeft(bShift)
				return True
			# Right
			if app.VK_RIGHT == key:
				ime.MoveRight(bShift)
				return True
			# Home
			if app.VK_HOME == key:
				ime.MoveHome(bShift)
				return True
			# End
			if app.VK_END == key:
				ime.MoveEnd(bShift)
				return True
		else:
			# Left
			if app.VK_LEFT == key:
				ime.MoveLeft()
				return True
			# Right
			if app.VK_RIGHT == key:
				ime.MoveRight()
				return True

			# Home
			if app.VK_HOME == key:
				ime.MoveHome()
				return True
			# End
			if app.VK_END == key:
				ime.MoveEnd()
				return True

# 11. Search inside class EditLine.OnMouseLeftButtonDown():
		self.SetFocus()
		PixelPosition = wndMgr.GetCursorPosition(self.hWnd)
		ime.SetCursorPosition(PixelPosition)

# 12. Replace with:
		self.SetFocus()
		if app.ENABLE_EDITLINE_SELECTION:
			bShift = app.IsPressed(app.DIK_LSHIFT) or app.IsPressed(app.DIK_RSHIFT)
			PixelPosition = wndMgr.GetSelectionCursorPosition(self.hWnd)
			ime.SetCursorPosition(PixelPosition, bShift)
			self.isDragSelecting = True
		else:
			PixelPosition = wndMgr.GetCursorPosition(self.hWnd)
			ime.SetCursorPosition(PixelPosition)

	if app.ENABLE_EDITLINE_SELECTION:
		def OnMouseDrag(self, x, y):
			if self.isDragSelecting and self.IsFocus():
				PixelPosition = wndMgr.GetSelectionCursorPosition(self.hWnd)
				ime.SetCursorPosition(PixelPosition, True)

		def OnMouseLeftButtonUp(self):
			self.isDragSelecting = False

		def OnMouseLeftButtonDoubleClick(self):
			if False == self.IsIn():
				return False

			self.SetFocus()
			ime.SelectAll()
			return True

# 13. Search inside class EditLineCentered.OnMouseLeftButtonDown():
	def OnMouseLeftButtonDown(self):
		if self.IsIn():
			EditLine.SetFocus(self)
			ime.SetCursorPosition(wndMgr.GetCursorPosition(self.hWnd))

# 14. Replace with:
	def OnMouseLeftButtonDown(self):
		if self.IsIn():
			if app.ENABLE_EDITLINE_SELECTION:
				EditLine.OnMouseLeftButtonDown(self)
			else:
				EditLine.SetFocus(self)
				ime.SetCursorPosition(wndMgr.GetCursorPosition(self.hWnd))
