#pragma once

#include "image.h"
#include "vector.h"

class ImageParser
{	
public:
	using Color = ColorUtils::Pixel;
	using ColorCounter = ColorUtils::ColorCounter;

	ImageParser(Image&& image);

	bool validPixelCoors(const Vector& p) const;
	const Color& getPixel(int y, int x)  const;
	
	Image getSubimage(const Vector& corner, const Vector& diameter) const;
	ColorCounter getColorsCounter(const Vector& corner, const Vector& diameter) const;
	bool recognizeColor(const Vector& corner, const Vector& diameter, const Color& color) const;

	template <typename T>
	bool pixelHasColor(const Vector& p, const T& color)  const;
	
	template <typename T>
	void progressThroughColor(Vector& p, const Vector& direction, const T& color)  const;

	template <typename T>
	void progressUntilColor(Vector& p, const Vector& direction, const T& color)  const;

	template <typename T>
	Vector offsetThroughColor(const Vector& p, const Vector& direction, const T& color)  const;

	template <typename T>
	Vector offsetUntilColor(const Vector& p, const Vector& direction, const T& color)  const;

	template <typename T>
	Vector getRectDiameter(const Vector& corner, const T& color) const;

	int lengthOfIthField(int imageLength, int tableLength, int i) const;

protected:
	Image image;
};
