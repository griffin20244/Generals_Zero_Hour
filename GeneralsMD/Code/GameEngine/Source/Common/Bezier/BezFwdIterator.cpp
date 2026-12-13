/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"
#include "Common/BezFwdIterator.h"

//-------------------------------------------------------------------------------------------------
BezFwdIterator::BezFwdIterator(): mStep(0), mStepsDesired(0)
{ 
	// Added by Sadullah Nader
	mCurrPoint.zero();
	mDDDq.zero();
	mDDq.zero();
	mDq.zero();
} 

//-------------------------------------------------------------------------------------------------
BezFwdIterator::BezFwdIterator(Int stepsDesired, const BezierSegment *bezSeg)
{
	// Added by Sadullah Nader
	mCurrPoint.zero();
	mDDDq.zero();
	mDDq.zero();
	mDq.zero();
	//

	mStepsDesired = stepsDesired;
	mBezSeg = (*bezSeg);
}

//-------------------------------------------------------------------------------------------------
void BezFwdIterator::start(void)
{
	mStep = 0;

	if (mStepsDesired <= 1)
		return;

	float d	 = 1.0f / (mStepsDesired - 1);
	float d2 = d * d;
	float d3 = d * d2;

	const Coord3D& p0 = mBezSeg.m_controlPoints[0];
	const Coord3D& p1 = mBezSeg.m_controlPoints[1];
	const Coord3D& p2 = mBezSeg.m_controlPoints[2];
	const Coord3D& p3 = mBezSeg.m_controlPoints[3];

	// Coefficients of P(t) = a*t^3 + b*t^2 + c*t + p0.
	// These are the same coefficients produced by the legacy Bezier basis
	// matrix, expressed directly to avoid the DirectX 8 math dependency.
	const float a[3] = {
		-p0.x + 3.0f * p1.x - 3.0f * p2.x + p3.x,
		-p0.y + 3.0f * p1.y - 3.0f * p2.y + p3.y,
		-p0.z + 3.0f * p1.z - 3.0f * p2.z + p3.z
	};
	const float b[3] = {
		 3.0f * p0.x - 6.0f * p1.x + 3.0f * p2.x,
		 3.0f * p0.y - 6.0f * p1.y + 3.0f * p2.y,
		 3.0f * p0.z - 6.0f * p1.z + 3.0f * p2.z
	};
	const float c[3] = {
		-3.0f * p0.x + 3.0f * p1.x,
		-3.0f * p0.y + 3.0f * p1.y,
		-3.0f * p0.z + 3.0f * p1.z
	};

	mCurrPoint = p0;

	float* firstDifference[3] = { &mDq.x, &mDq.y, &mDq.z };
	float* secondDifference[3] = { &mDDq.x, &mDDq.y, &mDDq.z };
	float* thirdDifference[3] = { &mDDDq.x, &mDDDq.y, &mDDDq.z };

	for (Int axis = 0; axis < 3; ++axis) {
		(*firstDifference[axis]) = a[axis] * d3 + b[axis] * d2 + c[axis] * d;
		(*secondDifference[axis]) = 6.0f * a[axis] * d3 + 2.0f * b[axis] * d2;
		(*thirdDifference[axis]) = 6.0f * a[axis] * d3;
	}
}

//-------------------------------------------------------------------------------------------------
Bool BezFwdIterator::done(void)
{
	return (mStep >= mStepsDesired);
}

//-------------------------------------------------------------------------------------------------
const Coord3D& BezFwdIterator::getCurrent(void) const
{
	return mCurrPoint;
}

//-------------------------------------------------------------------------------------------------
void BezFwdIterator::next(void)
{
	mCurrPoint.add(&mDq);
	mDq.add(&mDDq);
	mDDq.add(&mDDDq);

	++mStep;
}

