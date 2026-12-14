#include"httplib.hpp"
#include<iostream>
#include"SQLiteCpp.h"
#include"DataAccess.hpp"
#include"beast.hpp"



#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>


namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;



void handle_request(tcp::socket &socket) {

    beast::flat_buffer buffer;
    http::request<http::string_body> req;
    http::read(socket, buffer, req);
    std::string& body = req.body();
    std::cout << body << "\n";

    http::response<http::string_body> resp;
    resp.result(http::status::accepted);
    resp.version(req.version());
    resp.body() = "Hello World";
    resp.prepare_payload();

    http::write(socket, resp);
    

}










// int main(int argc, char const *argv[]) {
//     /* code */
//     std::cout << "hello world" << "\n";
//     try {
//         // Open a database file
//         SQLite::Database    db("example.db3", SQLite::OPEN_READWRITE);//had to be in the same path as the source file and not the binary
        
//         //std::vector<std::string> cols; 
//         // SQLite::Statement stm (db, "select name from pragma_table_info('test')"); 
        
//         // while(stm.executeStep()) {
//         //     std::cout << "column: " << stm.getColumn("name").getString() << "\n";
//         // }
//         SQLite::Statement create(db, "create table if not exists activity_themes (id integer primary key, theme text)");
//         std::cout << ((create.exec() == 0) ? "table creation failed or already exists" : "created") << "\n";

//         DataAccess<DBTheme> theme_repo;
//         //DBTheme theme(1, "Green Economy");
//         //std::cout << "still running\n";

//         //std::cout << theme_repo.save(theme, db) ? "inserted\n" : "insertion failed\n";
        
        




//     } catch (std::exception &e) {
//         std::cout << e.what();
//         return 1;
//     }

//     //     SQLite::Statement create(db, "Create table if not exists test (id integer primary key, value text, size integer)");
//     //     int code = create.exec();
//     //     std::cout << "code: " << code << "\n";
//     //     SQLite::Statement insert(db, "insert into test (id, value, size) values (?, ?, ?)");
//     //     std::string s = "Hello world :)";
//     //     insert.bind(1,1);
//     //     insert.bind(2, s.c_str());
//     //     insert.bind(3,(uint32_t) s.size());
//     //     std::cout << insert.exec() << "\n";
//     //     // Compile a SQL query, containing one parameter (index 1)
//     //     SQLite::Statement query(db, "SELECT * FROM test WHERE size > ?");

//     //     // Bind the integer value 6 to the first parameter of the SQL query
//     //     query.bind(1, 6);

//     //     // Loop to execute the query step by step, to get rows of result
//     //     while (query.executeStep()) {
//     //         // Demonstrate how to get some typed column value
//     //         int         id      = query.getColumn(0);
//     //         const char* value   = query.getColumn(1);
//     //         size_t         size    = (size_t)(query.getColumn(2).getInt());

//     //         std::cout << "row: " << id << ", " << value << ", " << size << std::endl;
//     //     }
//     // }
//     // catch (std::exception& e) {
        
//     //     std::cout << "exception: " << e.what() << std::endl;
//     //     return 1;
//     // }

//     // httplib::Server server;
    
//     // server.Get("/test", [] (const httplib::Request &req, httplib::Response &resp) {
//     //     std::cout << "request received, contents: " << req.body << "\n";
//     //     req.
//     //     resp.status = 200;
//     //     resp.body = "Hello world from server!"; 
//     // });
    

//     // server.listen("127.0.0.1", 8080);






//     return 0;
// }

int main(int argc, char const *argv[])
{
    net::io_context io{1};
    tcp::acceptor acceptor{io, {net::ip::make_address_v4("127.0.0.1"), 8080}};
    tcp::socket socket = acceptor.accept();
    handle_request(socket);
    return 0;
}
