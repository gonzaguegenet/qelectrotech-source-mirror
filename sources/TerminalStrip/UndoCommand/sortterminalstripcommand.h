/*
	Copyright 2006-2026 The QElectroTech Team
	This file is part of QElectroTech.

	QElectroTech is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 2 of the License, or
	(at your option) any later version.

	QElectroTech is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with QElectroTech.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef SORTTERMINALSTRIPCOMMAND_H
#define SORTTERMINALSTRIPCOMMAND_H

#include <TerminalStrip/terminalstrip.h>

#include <QHash>
#include <QList>
#include <QUndoCommand>
#include <QPointer>
#include <QSharedPointer>
#include <QVector>

class TerminalStrip;
class PhysicalTerminal;
class RealTerminal;

/**
 * @brief The SortTerminalStripCommand class
 * An undo command use to sort the terminals element who
 * compose a terminal strip
 */
class SortTerminalStripCommand : public QUndoCommand
{
	public:
		SortTerminalStripCommand(TerminalStrip *strip, QUndoCommand *parent = nullptr);

		void undo() override;
		void redo() override;

		/**
		 * @brief planOrderLessThan
		 * Order two real terminals the way the plan is drawn : folio by
		 * folio, then left to right (top to bottom only breaks ties
		 * within a column). A spare has no folio and comes last, by
		 * label, and the label breaks every remaining tie (two
		 * terminals at the very same spot), which keeps the result
		 * stable.
		 *
		 * The auto import sorts with it too, so the order it works out
		 * cannot be rewritten by the SortTerminalStripCommand it then
		 * pushes for the strip it just created.
		 * @param a_ : first terminal
		 * @param b_ : second terminal
		 * @return true if @a a_ comes before @a b_
		 */
		static bool planOrderLessThan(const QSharedPointer<RealTerminal> &a_,
									  const QSharedPointer<RealTerminal> &b_);

		/**
		 * @brief labelOrderLessThan
		 * Order two real terminals by their label, in natural order
		 * ("X1:2" before "X1:10"); two terminals of the same label keep
		 * the plan order (@sa planOrderLessThan).
		 * @param a_ : first terminal
		 * @param b_ : second terminal
		 * @return true if @a a_ comes before @a b_
		 */
		static bool labelOrderLessThan(const QSharedPointer<RealTerminal> &a_,
									   const QSharedPointer<RealTerminal> &b_);

	private:
		void sort();

	private:
		QPointer<TerminalStrip> m_strip;
		QVector<QSharedPointer<PhysicalTerminal>> m_old_order,
												  m_new_order;
			//What the drawing says about the bridges before and after:
			//the sorting brings the bridges in step with the plan too,
			//and one undo takes both back
			//What the drawing says about the bridges, for every strip of
			//the project: one click brings them all in step, whichever
			//strip the button was pressed in
		QHash<TerminalStrip *, QList<TerminalStrip::DrawingBridge>> m_bridges_before;
		QHash<TerminalStrip *, QList<TerminalStrip::DrawingBridge>> m_bridges_after;
};

/**
 * @brief The MoveTerminalsCommand class
 * An undo command which moves some terminals of a strip one place up or
 * down, by hand: the order the drawing or the labels give is not always
 * the order on the rail (a terminal added afterwards, an earth terminal
 * put where the wires come in...).
 */
class MoveTerminalsCommand : public QUndoCommand
{
	public:
		MoveTerminalsCommand(TerminalStrip *strip,
							 const QVector<QSharedPointer<PhysicalTerminal>> &moved,
							 bool up,
							 QUndoCommand *parent = nullptr);

		void undo() override;
		void redo() override;
			///Whether the move changes anything: the terminals asked for
			///already stand at the end they are moved to
		bool changesOrder() const { return m_old_order != m_new_order; }

		/**
		 * @brief movedOrder
		 * @param order : the order of the strip
		 * @param moved : the terminals to move
		 * @param up : one place up (towards the first position), else down
		 * @return @p order with every terminal of @p moved one place up
		 * or down. Moved terminals which stand next to each other move as
		 * a block, in their own order; a block already at the end it is
		 * moved to stays there, and so does what follows it.
		 */
		static QVector<QSharedPointer<PhysicalTerminal>> movedOrder(
			QVector<QSharedPointer<PhysicalTerminal>> order,
			const QVector<QSharedPointer<PhysicalTerminal>> &moved,
			bool up);

	private:
		QPointer<TerminalStrip> m_strip;
		QVector<QSharedPointer<PhysicalTerminal>> m_old_order,
												  m_new_order;
};

#endif // SORTTERMINALSTRIPCOMMAND_H
