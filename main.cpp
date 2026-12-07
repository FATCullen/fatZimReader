#include <zim/archive.h>
#include <zim/entry.h>
#include <zim/item.h>
#include <zim/error.h>
#include <zim/search.h>

#include <lexbor/html/parser.h>
#include <lexbor/dom/interfaces/element.h>

#include <iostream>
#include <memory>
#include <string_view>

// Recursive AST / DOM walker
void print_tree(lxb_dom_node_t* node, int depth = 0) {
    for (int i = 0; i < depth; ++i) std::cout << "  ";

    if (node->type == LXB_DOM_NODE_TYPE_ELEMENT) {
        size_t len = 0;
        const lxb_char_t* name = lxb_dom_element_qualified_name(
            lxb_dom_interface_element(node), &len);
        std::cout << "<" << std::string_view(reinterpret_cast<const char*>(name), len) << ">\n";
    } else if (node->type == LXB_DOM_NODE_TYPE_TEXT) {
        size_t len = 0;
        const lxb_char_t* text = lxb_dom_node_text_content(node, &len);
        std::cout << "TEXT: \"" << std::string_view(reinterpret_cast<const char*>(text), len) << "\"\n";
    }

    for (lxb_dom_node_t* child = node->first_child; child != nullptr; child = child->next) {
        print_tree(child, depth + 1);
    }
}

int main () {
    zim::Archive archive("wikipedia_test.zim");

    try {
        zim::Entry e = archive.getEntryByPath("1910_Cuba_hurricane");
        zim::Blob blob = e.getItem(true).getData();

        std::string_view html(blob.data(), blob.size());

        // Manage Lexbor document lifetime with RAII
        auto doc_deleter = [](lxb_html_document_t* doc) { lxb_html_document_destroy(doc); };
        std::unique_ptr<lxb_html_document_t, decltype(doc_deleter)> doc(
            lxb_html_document_create(), doc_deleter);

        lxb_status_t status = lxb_html_document_parse(
            doc.get(),
            reinterpret_cast<const lxb_char_t*>(html.data()),
            html.size()
        );

        if (status == LXB_STATUS_OK) {
            print_tree(lxb_dom_interface_node(doc->body));
        }
    } catch (zim::EntryNotFound& e) {
        std::cerr << "No entry 1910_Cuba_hurricane" << std::endl;
        return 0;
    }

    // zim::Searcher searcher(archive);

    // zim::Query query;
    // query.setQuery("bar");

    // zim::Search search = searcher.search(query);

    // zim::SearchResultSet results = search.getResults(10, 20);

    // for(auto entry: results) {
    //     std::cout << entry.getPath() << std::endl;
    // }

    return 0;
}