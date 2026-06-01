#include <rfmel/rfmeltypes/JobDataFormat.h>

#include <arpa/inet.h>

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <variant>

int main()
{
    using namespace ams::iface::rfmel;

    static_assert(DataPacketSmall::byte_capacity == Small);
    static_assert(DataPacketMedium::byte_capacity == Medium);
    static_assert(DataPacketLarge::byte_capacity == Large);
    static_assert(DataPacketExtraLarge::byte_capacity == ExtraLarge);
    static_assert(sizeof(DataPacketSmall) == Small);
    static_assert(sizeof(DataPacketMedium) == Medium);
    static_assert(sizeof(DataPacketLarge) == Large);
    static_assert(sizeof(DataPacketExtraLarge) == ExtraLarge);
    static_assert(AmsVitaDataPacketPayloadBytes<Small> == 480U);
    static_assert(AmsVitaDataPacketPayloadBytes<Medium> == 992U);
    static_assert(AmsVitaDataPacketPayloadBytes<Large> == 8160U);
    static_assert(AmsVitaDataPacketPayloadBytes<ExtraLarge> == 32736U);

    DataPacketSmall packet{};
    auto builder = packet.builder();
    builder.setStreamId(0x12345678U);
    builder.setTimestampInt(0x10203040U);
    builder.setTimestampFracHigh(0x50607080U);
    builder.setTimestampFracLow(0x90A0B0C0U);

    const std::array<uint32_t, 2> payload = {htonl(0x01020304U), htonl(0xA0B0C0D0U)};
    builder.setPayload(std::span<const uint32_t>(payload.data(), payload.size()));

    const std::size_t written_words = builder.finalize();
    assert(written_words == ams::iface::vita::DataPacketView::getPrologueWords() + payload.size() + 1U);

    const auto view = packet.view();
    assert(view.isValid());
    assert(static_cast<std::size_t>(view.getPacketSize()) == written_words);
    assert(view.getPayload().size() == payload.size());
    assert(view.getPayload()[0] == payload[0]);

    JobDataPointer pointer = &packet;
    assert(std::holds_alternative<DataPacketSmall*>(pointer));

    return 0;
}
