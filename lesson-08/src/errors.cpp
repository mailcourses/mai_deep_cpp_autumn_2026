#include <iostream>
#include <system_error>

enum class HttpCode
{
    OK = 200,
    NOT_FOUND = 404,
    I_AM_TEAPOT = 234,
    INTERNAL_SERVER_ERROR = 500
};

class HttpCategory : public std::error_category
{
public:
    const char* name() const noexcept override
    {
        return "http";
    }

    std::string message(int code) const override
    {
        switch(code)
        {
            case 200:
                return "ok";
            case 234:
                return "i'm a teampot";
            case 404:
                return "not found";
            case 500:
                return "internal server error";
            default:
                return "unknown code";
        }
    }
};

std::error_code make_error_code(HttpCode code)
{
    static const HttpCategory instance;
    return std::error_code(static_cast<int>(code), instance);
}

std::error_code download(const std::string& url)
{
    if (url == "https://vk.com")
        return make_error_code(HttpCode::OK);
    if (url == "https://google.com")
        return make_error_code(HttpCode::NOT_FOUND);
    return make_error_code(HttpCode::INTERNAL_SERVER_ERROR);
}

int main()
{
    {
        for (const auto& url : {"https://vk.com", "https://google.com", "https://ya.ru"} )
        {
            std::cout << "url: " << url << std::endl;
            auto code = download(url);
            if (code)
            {
                std::cerr << code << std::endl;
                std::cerr << code.message() << std::endl;
            }
        }
    }
}
