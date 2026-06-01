#pragma once

#include <rfmel/rfmeltypes/RFMELStatusEnums.h>
#include <rfmel/uci_common/Point3D.h>
#include <utility>
#include <vector>

namespace ams::iface::rfmel
{
	/// @brief TBD
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class Polygon
	{
	public:
		Polygon() = default;
		Polygon(LineProjection line, std::vector<Point3D>& p) : lineProjection{line}, points{p}
		{
		}
		~Polygon() = default;
		Polygon(const Polygon&) = default;
		Polygon(Polygon&& other) noexcept : Polygon()
		{
			*this = std::move(other);
		}
		Polygon& operator=(Polygon&& other) noexcept
		{
			if(this != &other)
			{
				lineProjection = other.lineProjection;
				points = std::move(other.points);
			}
			return *this;
		}
		Polygon& operator=(const Polygon&) = default;

		[[nodiscard]] const LineProjection& getLineProjection() const
		{
			return this->lineProjection;
		}
		void setLineProjection(LineProjection newValue)
		{
			this->lineProjection = newValue;
		}
		[[nodiscard]] const std::vector<Point3D>& getPoints() const
		{
			return this->points;
		}
		// replace the existing vector with a new vector
		void setPoints(const std::vector<Point3D>& newValue)
		{
			this->points = newValue;
		}
		// add a new element to the vector
		void addPoint(const Point3D& pt)
		{
			this->points.push_back(pt);
		}

	private:
		LineProjection lineProjection{LineProjection::NotSet};
		std::vector<Point3D> points;
	};
} // namespace ams::iface::rfmel
