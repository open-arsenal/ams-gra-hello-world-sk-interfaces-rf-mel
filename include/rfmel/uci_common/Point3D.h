#pragma once

namespace ams::iface::rfmel
{
	/// @brief TBD
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class Point3D
	{
	public:
		Point3D() = default;
		Point3D(double lat, double lon, double alt) : latitude{lat}, longitude{lon}, altitude{alt}
		{
		}
		~Point3D() = default;
		Point3D(const Point3D&) = default;
		Point3D(Point3D&&) = default;
		Point3D& operator=(const Point3D&) = default;
		Point3D& operator=(Point3D&&) = default;

		[[nodiscard]] double getLatitude() const
		{
			return this->latitude;
		}
		void setLatitude(double newValue)
		{
			this->latitude = newValue;
		}
		[[nodiscard]] double getLongitude() const
		{
			return this->longitude;
		}
		void setLongitude(double newValue)
		{
			this->longitude = newValue;
		}
		[[nodiscard]] double getAltitude() const
		{
			return this->altitude;
		}
		void setAltitude(double newValue)
		{
			this->altitude = newValue;
		}

	private:
		double latitude{0.0};
		double longitude{0.0};
		double altitude{0.0};
	};
} // namespace ams::iface::rfmel
